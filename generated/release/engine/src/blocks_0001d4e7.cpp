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
__attribute__((noinline)) void fn_0041d4e7(X86 *RECOMP_CTX c) {
    {   /* 0041d4e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41d4e9u; recomp_jump(c, 0x41d4ecu); return; }  /* 0041d4e9 JNE 0x41d4ec */
    c->eip = 0x41d4e9u; recomp_jump(c, 0x41d4ebu); return;
}
__attribute__((noinline)) void fn_0041d4eb(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d4eb RET */
}
__attribute__((noinline)) void fn_0041d4ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d4ec MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d4ef RET */
}
__attribute__((noinline)) void fn_0041d4f0(X86 *RECOMP_CTX c) {
    {   /* 0041d4f0 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d4f2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d4f7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d4f2u; recomp_jump(c, 0x41d4f7u); return;
}
__attribute__((noinline)) void fn_0041d4f7(X86 *RECOMP_CTX c) {
    {   /* 0041d4f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41d4f9u; recomp_jump(c, 0x41d4feu); return; }  /* 0041d4f9 JNE 0x41d4fe */
    c->eip = 0x41d4f9u; recomp_jump(c, 0x41d4fbu); return;
}
__attribute__((noinline)) void fn_0041d4fb(X86 *RECOMP_CTX c) {
    {   /* 0041d4fb OR AL,0xff */
        uint32_t r_ = ((uint8_t)c->r[0] | 0xffu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d4fd RET */
}
__attribute__((noinline)) void fn_0041d4fe(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xcu))) & 0xffu);  /* 0041d4fe MOV AL,byte ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d501 RET */
}
__attribute__((noinline)) void fn_0041d510(X86 *RECOMP_CTX c) {
    {   /* 0041d510 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d512 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d517u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d512u; recomp_jump(c, 0x41d517u); return;
}
__attribute__((noinline)) void fn_0041d517(X86 *RECOMP_CTX c) {
    {   /* 0041d517 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41d519u; recomp_jump(c, 0x41d51cu); return; }  /* 0041d519 JNE 0x41d51c */
    c->eip = 0x41d519u; recomp_jump(c, 0x41d51bu); return;
}
__attribute__((noinline)) void fn_0041d51b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d51b RET */
}
__attribute__((noinline)) void fn_0041d51c(X86 *RECOMP_CTX c) {
    {   /* 0041d51c ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d51f RET */
}
__attribute__((noinline)) void fn_0041d520(X86 *RECOMP_CTX c) {
    {   /* 0041d520 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d522 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041d527 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041d52d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041d52e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041d535 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d536 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d537 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d538 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041d53a MOV EDI,ECX */
    {   /* 0041d53c CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d541u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d53cu; recomp_jump(c, 0x41d541u); return;
}
__attribute__((noinline)) void fn_0041d541(X86 *RECOMP_CTX c) {
    {   /* 0041d541 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041d543 CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x41d545u; recomp_jump(c, 0x41d57du); return; }  /* 0041d545 JNE 0x41d57d */
    c->eip = 0x41d545u; recomp_jump(c, 0x41d547u); return;
}
__attribute__((noinline)) void fn_0041d547(X86 *RECOMP_CTX c) {
    {   /* 0041d547 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d549 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d54eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41d549u; recomp_jump(c, 0x41d54eu); return;
}
__attribute__((noinline)) void fn_0041d54e(X86 *RECOMP_CTX c) {
    {   /* 0041d54e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041d551 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041d555 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0041d557 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x41d55bu; recomp_jump(c, 0x41d56bu); return; }  /* 0041d55b JE 0x41d56b */
    c->eip = 0x41d55bu; recomp_jump(c, 0x41d55du); return;
}
__attribute__((noinline)) void fn_0041d55d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0041d55d MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0041d561 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d562 MOV ECX,EAX */
    {   /* 0041d564 CALL 0x428eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d569u);
        recomp_call(c, 0x428eb0u);
    }
    c->eip = 0x41d564u; recomp_jump(c, 0x41d569u); return;
}
__attribute__((noinline)) void fn_0041d569(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041d569 MOV ESI,EAX */
    c->eip = 0x41d569u; recomp_jump(c, 0x41d56bu); return;
}
__attribute__((noinline)) void fn_0041d56b(X86 *RECOMP_CTX c) {
    {   /* 0041d56b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041d56c MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041d56e MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0041d576 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d57bu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41d576u; recomp_jump(c, 0x41d57bu); return;
}
__attribute__((noinline)) void fn_0041d57b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0041d57b MOV EAX,ESI */
    c->eip = 0x41d57bu; recomp_jump(c, 0x41d57du); return;
}
__attribute__((noinline)) void fn_0041d57d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041d57d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0041d581 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041d582 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d583 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d58a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d58d RET 0x4 */
}
__attribute__((noinline)) void fn_0041d590(X86 *RECOMP_CTX c) {
    {   /* 0041d590 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d592 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041d597 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041d59d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041d59e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041d5a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d5a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d5a7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d5a8 PUSH 0x31 */
        uint32_t v_ = 0x31u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041d5aa MOV EDI,ECX */
    {   /* 0041d5ac CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d5b1u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d5acu; recomp_jump(c, 0x41d5b1u); return;
}
__attribute__((noinline)) void fn_0041d5b1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041d5b1 MOV ESI,EAX */
    {   /* 0041d5b3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d5b5u; recomp_jump(c, 0x41d5dfu); return; }  /* 0041d5b5 JE 0x41d5df */
    c->eip = 0x41d5b5u; recomp_jump(c, 0x41d5b7u); return;
}
__attribute__((noinline)) void fn_0041d5b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0041d5b7 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0041d5ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d5bb CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d5c0u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x41d5bbu; recomp_jump(c, 0x41d5c0u); return;
}
__attribute__((noinline)) void fn_0041d5c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0041d5c0 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0041d5c4 ADD ESP,0x4 */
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
    {   /* 0041d5c7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0041d5c8 MOV dword ptr [ESI + 0xc],ECX */
    c->r[0] = c->r[6];  /* 0041d5cb MOV EAX,ESI */
    {   /* 0041d5cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041d5ce MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d5d2 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d5d9 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d5dc RET 0x4 */
}
__attribute__((noinline)) void fn_0041d5df(X86 *RECOMP_CTX c) {
    {   /* 0041d5df PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d5e1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d5e6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41d5e1u; recomp_jump(c, 0x41d5e6u); return;
}
__attribute__((noinline)) void fn_0041d5e6(X86 *RECOMP_CTX c) {
    {   /* 0041d5e6 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041d5e9 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041d5ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0041d5ef MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x41d5f7u; recomp_jump(c, 0x41d609u); return; }  /* 0041d5f7 JE 0x41d609 */
    c->eip = 0x41d5f7u; recomp_jump(c, 0x41d5f9u); return;
}
__attribute__((noinline)) void fn_0041d5f9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0041d5f9 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0041d5fd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d5fe MOV ECX,EAX */
    {   /* 0041d600 CALL 0x427a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d605u);
        recomp_call(c, 0x427a00u);
    }
    c->eip = 0x41d600u; recomp_jump(c, 0x41d605u); return;
}
__attribute__((noinline)) void fn_0041d605(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041d605 MOV ESI,EAX */
    c->eip = 0x41d607u; recomp_jump(c, 0x41d60bu); return;  /* 0041d607 JMP 0x41d60b */
}
__attribute__((noinline)) void fn_0041d609(X86 *RECOMP_CTX c) {
    {   /* 0041d609 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41d609u; recomp_jump(c, 0x41d60bu); return;
}
__attribute__((noinline)) void fn_0041d60b(X86 *RECOMP_CTX c) {
    {   /* 0041d60b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041d60c MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041d60e MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0041d616 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d61bu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41d616u; recomp_jump(c, 0x41d61bu); return;
}
__attribute__((noinline)) void fn_0041d61b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041d61b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0041d61f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0041d620 MOV EAX,ESI */
    {   /* 0041d622 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d623 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d62a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d62d RET 0x4 */
}
__attribute__((noinline)) void fn_0041d630(X86 *RECOMP_CTX c) {
    {   /* 0041d630 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d632 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041d637 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041d63d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041d63e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041d645 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d646 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d647 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d648 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041d64a MOV EDI,ECX */
    {   /* 0041d64c CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d651u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d64cu; recomp_jump(c, 0x41d651u); return;
}
__attribute__((noinline)) void fn_0041d651(X86 *RECOMP_CTX c) {
    {   /* 0041d651 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041d653 CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x41d655u; recomp_jump(c, 0x41d688u); return; }  /* 0041d655 JNE 0x41d688 */
    c->eip = 0x41d655u; recomp_jump(c, 0x41d657u); return;
}
__attribute__((noinline)) void fn_0041d657(X86 *RECOMP_CTX c) {
    {   /* 0041d657 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d659 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d65eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41d659u; recomp_jump(c, 0x41d65eu); return;
}
__attribute__((noinline)) void fn_0041d65e(X86 *RECOMP_CTX c) {
    {   /* 0041d65e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041d661 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041d665 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0041d667 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x41d66bu; recomp_jump(c, 0x41d676u); return; }  /* 0041d66b JE 0x41d676 */
    c->eip = 0x41d66bu; recomp_jump(c, 0x41d66du); return;
}
__attribute__((noinline)) void fn_0041d66d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041d66d MOV ECX,EAX */
    {   /* 0041d66f CALL 0x427c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d674u);
        recomp_call(c, 0x427c00u);
    }
    c->eip = 0x41d66fu; recomp_jump(c, 0x41d674u); return;
}
__attribute__((noinline)) void fn_0041d674(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041d674 MOV ESI,EAX */
    c->eip = 0x41d674u; recomp_jump(c, 0x41d676u); return;
}
__attribute__((noinline)) void fn_0041d676(X86 *RECOMP_CTX c) {
    {   /* 0041d676 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041d677 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041d679 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0041d681 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d686u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41d681u; recomp_jump(c, 0x41d686u); return;
}
__attribute__((noinline)) void fn_0041d686(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0041d686 MOV EAX,ESI */
    c->eip = 0x41d686u; recomp_jump(c, 0x41d688u); return;
}
__attribute__((noinline)) void fn_0041d688(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041d688 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0041d68c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041d68d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d68e MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d695 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d698 RET */
}
__attribute__((noinline)) void fn_0041d6a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041d6a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041d6a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d6a8 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d6ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041d6ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0041d6b5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0041d6b6 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0041d6ba TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041d6bc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041d6bd MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x41d6bfu; recomp_jump(c, 0x41d718u); return; }  /* 0041d6bf JE 0x41d718 */
    c->eip = 0x41d6bfu; recomp_jump(c, 0x41d6c1u); return;
}
__attribute__((noinline)) void fn_0041d6c1(X86 *RECOMP_CTX c) {
    {   /* 0041d6c1 PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d6c3 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d6c8u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d6c3u; recomp_jump(c, 0x41d6c8u); return;
}
__attribute__((noinline)) void fn_0041d6c8(X86 *RECOMP_CTX c) {
    {   /* 0041d6c8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d6cau; recomp_jump(c, 0x41d6e2u); return; }  /* 0041d6ca JE 0x41d6e2 */
    c->eip = 0x41d6cau; recomp_jump(c, 0x41d6ccu); return;
}
__attribute__((noinline)) void fn_0041d6cc(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[6]));  /* 0041d6cc MOV dword ptr [EAX + 0xc],ESI */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041d6cf MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d6d3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d6da POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041d6db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041d6dc ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d6df RET 0x4 */
}
__attribute__((noinline)) void fn_0041d6e2(X86 *RECOMP_CTX c) {
    {   /* 0041d6e2 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d6e4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d6e9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41d6e4u; recomp_jump(c, 0x41d6e9u); return;
}
__attribute__((noinline)) void fn_0041d6e9(X86 *RECOMP_CTX c) {
    {   /* 0041d6e9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041d6ec MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041d6f0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041d6f2 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41d6fau; recomp_jump(c, 0x41d706u); return; }  /* 0041d6fa JE 0x41d706 */
    c->eip = 0x41d6fau; recomp_jump(c, 0x41d6fcu); return;
}
__attribute__((noinline)) void fn_0041d6fc(X86 *RECOMP_CTX c) {
    {   /* 0041d6fc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d6fd MOV ECX,EAX */
    {   /* 0041d6ff CALL 0x427c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d704u);
        recomp_call(c, 0x427c70u);
    }
    c->eip = 0x41d6ffu; recomp_jump(c, 0x41d704u); return;
}
__attribute__((noinline)) void fn_0041d704(X86 *RECOMP_CTX c) {
    c->eip = 0x41d704u; recomp_jump(c, 0x41d708u); return;  /* 0041d704 JMP 0x41d708 */
}
__attribute__((noinline)) void fn_0041d706(X86 *RECOMP_CTX c) {
    {   /* 0041d706 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41d706u; recomp_jump(c, 0x41d708u); return;
}
__attribute__((noinline)) void fn_0041d708(X86 *RECOMP_CTX c) {
    {   /* 0041d708 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041d709 MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041d70b MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041d713 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d718u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41d713u; recomp_jump(c, 0x41d718u); return;
}
__attribute__((noinline)) void fn_0041d718(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041d718 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041d71c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d71d MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d724 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041d725 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d728 RET 0x4 */
}
__attribute__((noinline)) void fn_0041d730(X86 *RECOMP_CTX c) {
    {   /* 0041d730 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d732 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041d737 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041d73d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041d73e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041d745 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d746 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d747 PUSH 0x2b */
        uint32_t v_ = 0x2bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041d749 MOV ESI,ECX */
    {   /* 0041d74b CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d750u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d74bu; recomp_jump(c, 0x41d750u); return;
}
__attribute__((noinline)) void fn_0041d750(X86 *RECOMP_CTX c) {
    {   /* 0041d750 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d752u; recomp_jump(c, 0x41d76du); return; }  /* 0041d752 JE 0x41d76d */
    c->eip = 0x41d752u; recomp_jump(c, 0x41d754u); return;
}
__attribute__((noinline)) void fn_0041d754(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041d754 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0041d758 MOV dword ptr [EAX + 0xc],ECX */
    {   /* 0041d75b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041d75c MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d760 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d767 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d76a RET 0x4 */
}
__attribute__((noinline)) void fn_0041d76d(X86 *RECOMP_CTX c) {
    {   /* 0041d76d PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d76f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d774u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41d76fu; recomp_jump(c, 0x41d774u); return;
}
__attribute__((noinline)) void fn_0041d774(X86 *RECOMP_CTX c) {
    {   /* 0041d774 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041d777 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041d77b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041d77d MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41d785u; recomp_jump(c, 0x41d795u); return; }  /* 0041d785 JE 0x41d795 */
    c->eip = 0x41d785u; recomp_jump(c, 0x41d787u); return;
}
__attribute__((noinline)) void fn_0041d787(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041d787 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0041d78b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d78c MOV ECX,EAX */
    {   /* 0041d78e CALL 0x427f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d793u);
        recomp_call(c, 0x427f10u);
    }
    c->eip = 0x41d78eu; recomp_jump(c, 0x41d793u); return;
}
__attribute__((noinline)) void fn_0041d793(X86 *RECOMP_CTX c) {
    c->eip = 0x41d793u; recomp_jump(c, 0x41d797u); return;  /* 0041d793 JMP 0x41d797 */
}
__attribute__((noinline)) void fn_0041d795(X86 *RECOMP_CTX c) {
    {   /* 0041d795 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41d795u; recomp_jump(c, 0x41d797u); return;
}
__attribute__((noinline)) void fn_0041d797(X86 *RECOMP_CTX c) {
    {   /* 0041d797 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041d798 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041d79a MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041d7a2 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d7a7u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41d7a2u; recomp_jump(c, 0x41d7a7u); return;
}
__attribute__((noinline)) void fn_0041d7a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041d7a7 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041d7ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d7ac MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d7b3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d7b6 RET 0x4 */
}
__attribute__((noinline)) void fn_0041d7c0(X86 *RECOMP_CTX c) {
    {   /* 0041d7c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d7c2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041d7c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041d7cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041d7ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0041d7d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d7d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d7d7 PUSH 0x2c */
        uint32_t v_ = 0x2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041d7d9 MOV ESI,ECX */
    {   /* 0041d7db CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d7e0u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d7dbu; recomp_jump(c, 0x41d7e0u); return;
}
__attribute__((noinline)) void fn_0041d7e0(X86 *RECOMP_CTX c) {
    {   /* 0041d7e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d7e2u; recomp_jump(c, 0x41d7fdu); return; }  /* 0041d7e2 JE 0x41d7fd */
    c->eip = 0x41d7e2u; recomp_jump(c, 0x41d7e4u); return;
}
__attribute__((noinline)) void fn_0041d7e4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0041d7e4 MOV CL,byte ptr [ESP + 0x18] */
    wr8((c->r[0] + 0xcu), (uint8_t)((uint8_t)c->r[1]));  /* 0041d7e8 MOV byte ptr [EAX + 0xc],CL */
    {   /* 0041d7eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041d7ec MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d7f0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d7f7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d7fa RET 0x4 */
}
__attribute__((noinline)) void fn_0041d7fd(X86 *RECOMP_CTX c) {
    {   /* 0041d7fd PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d7ff CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d804u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41d7ffu; recomp_jump(c, 0x41d804u); return;
}
__attribute__((noinline)) void fn_0041d804(X86 *RECOMP_CTX c) {
    {   /* 0041d804 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041d807 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041d80b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041d80d MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41d815u; recomp_jump(c, 0x41d825u); return; }  /* 0041d815 JE 0x41d825 */
    c->eip = 0x41d815u; recomp_jump(c, 0x41d817u); return;
}
__attribute__((noinline)) void fn_0041d817(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041d817 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0041d81b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d81c MOV ECX,EAX */
    {   /* 0041d81e CALL 0x427f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d823u);
        recomp_call(c, 0x427f90u);
    }
    c->eip = 0x41d81eu; recomp_jump(c, 0x41d823u); return;
}
__attribute__((noinline)) void fn_0041d823(X86 *RECOMP_CTX c) {
    c->eip = 0x41d823u; recomp_jump(c, 0x41d827u); return;  /* 0041d823 JMP 0x41d827 */
}
__attribute__((noinline)) void fn_0041d825(X86 *RECOMP_CTX c) {
    {   /* 0041d825 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41d825u; recomp_jump(c, 0x41d827u); return;
}
__attribute__((noinline)) void fn_0041d827(X86 *RECOMP_CTX c) {
    {   /* 0041d827 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041d828 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041d82a MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041d832 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d837u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41d832u; recomp_jump(c, 0x41d837u); return;
}
__attribute__((noinline)) void fn_0041d837(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041d837 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041d83b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d83c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d843 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d846 RET 0x4 */
}
__attribute__((noinline)) void fn_0041d850(X86 *RECOMP_CTX c) {
    {   /* 0041d850 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d852 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041d857 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041d85d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041d85e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041d865 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d866 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d867 PUSH 0x2d */
        uint32_t v_ = 0x2du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041d869 MOV ESI,ECX */
    {   /* 0041d86b CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d870u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d86bu; recomp_jump(c, 0x41d870u); return;
}
__attribute__((noinline)) void fn_0041d870(X86 *RECOMP_CTX c) {
    {   /* 0041d870 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d872u; recomp_jump(c, 0x41d88du); return; }  /* 0041d872 JE 0x41d88d */
    c->eip = 0x41d872u; recomp_jump(c, 0x41d874u); return;
}
__attribute__((noinline)) void fn_0041d874(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041d874 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0041d878 MOV dword ptr [EAX + 0xc],ECX */
    {   /* 0041d87b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041d87c MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d880 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d887 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d88a RET 0x4 */
}
__attribute__((noinline)) void fn_0041d88d(X86 *RECOMP_CTX c) {
    {   /* 0041d88d PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d88f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d894u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41d88fu; recomp_jump(c, 0x41d894u); return;
}
__attribute__((noinline)) void fn_0041d894(X86 *RECOMP_CTX c) {
    {   /* 0041d894 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041d897 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041d89b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041d89d MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41d8a5u; recomp_jump(c, 0x41d8b5u); return; }  /* 0041d8a5 JE 0x41d8b5 */
    c->eip = 0x41d8a5u; recomp_jump(c, 0x41d8a7u); return;
}
__attribute__((noinline)) void fn_0041d8a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041d8a7 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0041d8ab PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d8ac MOV ECX,EAX */
    {   /* 0041d8ae CALL 0x428000 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d8b3u);
        recomp_call(c, 0x428000u);
    }
    c->eip = 0x41d8aeu; recomp_jump(c, 0x41d8b3u); return;
}
__attribute__((noinline)) void fn_0041d8b3(X86 *RECOMP_CTX c) {
    c->eip = 0x41d8b3u; recomp_jump(c, 0x41d8b7u); return;  /* 0041d8b3 JMP 0x41d8b7 */
}
__attribute__((noinline)) void fn_0041d8b5(X86 *RECOMP_CTX c) {
    {   /* 0041d8b5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41d8b5u; recomp_jump(c, 0x41d8b7u); return;
}
__attribute__((noinline)) void fn_0041d8b7(X86 *RECOMP_CTX c) {
    {   /* 0041d8b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041d8b8 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041d8ba MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041d8c2 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d8c7u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41d8c2u; recomp_jump(c, 0x41d8c7u); return;
}
__attribute__((noinline)) void fn_0041d8c7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041d8c7 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041d8cb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d8cc MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d8d3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d8d6 RET 0x4 */
}
__attribute__((noinline)) void fn_0041d8e0(X86 *RECOMP_CTX c) {
    {   /* 0041d8e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d8e2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041d8e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041d8ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041d8ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0041d8f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d8f6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d8f7 PUSH 0x2e */
        uint32_t v_ = 0x2eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041d8f9 MOV ESI,ECX */
    {   /* 0041d8fb CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d900u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d8fbu; recomp_jump(c, 0x41d900u); return;
}
__attribute__((noinline)) void fn_0041d900(X86 *RECOMP_CTX c) {
    {   /* 0041d900 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d902u; recomp_jump(c, 0x41d91du); return; }  /* 0041d902 JE 0x41d91d */
    c->eip = 0x41d902u; recomp_jump(c, 0x41d904u); return;
}
__attribute__((noinline)) void fn_0041d904(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041d904 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0041d908 MOV dword ptr [EAX + 0xc],ECX */
    {   /* 0041d90b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041d90c MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d910 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d917 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d91a RET 0x4 */
}
__attribute__((noinline)) void fn_0041d91d(X86 *RECOMP_CTX c) {
    {   /* 0041d91d PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d91f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d924u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41d91fu; recomp_jump(c, 0x41d924u); return;
}
__attribute__((noinline)) void fn_0041d924(X86 *RECOMP_CTX c) {
    {   /* 0041d924 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041d927 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041d92b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041d92d MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41d935u; recomp_jump(c, 0x41d945u); return; }  /* 0041d935 JE 0x41d945 */
    c->eip = 0x41d935u; recomp_jump(c, 0x41d937u); return;
}
__attribute__((noinline)) void fn_0041d937(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041d937 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0041d93b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d93c MOV ECX,EAX */
    {   /* 0041d93e CALL 0x428080 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d943u);
        recomp_call(c, 0x428080u);
    }
    c->eip = 0x41d93eu; recomp_jump(c, 0x41d943u); return;
}
__attribute__((noinline)) void fn_0041d943(X86 *RECOMP_CTX c) {
    c->eip = 0x41d943u; recomp_jump(c, 0x41d947u); return;  /* 0041d943 JMP 0x41d947 */
}
__attribute__((noinline)) void fn_0041d945(X86 *RECOMP_CTX c) {
    {   /* 0041d945 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41d945u; recomp_jump(c, 0x41d947u); return;
}
__attribute__((noinline)) void fn_0041d947(X86 *RECOMP_CTX c) {
    {   /* 0041d947 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041d948 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041d94a MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041d952 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d957u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41d952u; recomp_jump(c, 0x41d957u); return;
}
__attribute__((noinline)) void fn_0041d957(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041d957 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041d95b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d95c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d963 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d966 RET 0x4 */
}
__attribute__((noinline)) void fn_0041d970(X86 *RECOMP_CTX c) {
    {   /* 0041d970 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d972 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041d977 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041d97d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041d97e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041d985 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d986 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d987 PUSH 0x2f */
        uint32_t v_ = 0x2fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041d989 MOV ESI,ECX */
    {   /* 0041d98b CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d990u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d98bu; recomp_jump(c, 0x41d990u); return;
}
__attribute__((noinline)) void fn_0041d990(X86 *RECOMP_CTX c) {
    {   /* 0041d990 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d992u; recomp_jump(c, 0x41d9adu); return; }  /* 0041d992 JE 0x41d9ad */
    c->eip = 0x41d992u; recomp_jump(c, 0x41d994u); return;
}
__attribute__((noinline)) void fn_0041d994(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0041d994 MOV CL,byte ptr [ESP + 0x18] */
    wr8((c->r[0] + 0xcu), (uint8_t)((uint8_t)c->r[1]));  /* 0041d998 MOV byte ptr [EAX + 0xc],CL */
    {   /* 0041d99b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041d99c MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d9a0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d9a7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d9aa RET 0x4 */
}
__attribute__((noinline)) void fn_0041d9ad(X86 *RECOMP_CTX c) {
    {   /* 0041d9ad PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d9af CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d9b4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41d9afu; recomp_jump(c, 0x41d9b4u); return;
}
__attribute__((noinline)) void fn_0041d9b4(X86 *RECOMP_CTX c) {
    {   /* 0041d9b4 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041d9b7 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041d9bb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041d9bd MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41d9c5u; recomp_jump(c, 0x41d9d5u); return; }  /* 0041d9c5 JE 0x41d9d5 */
    c->eip = 0x41d9c5u; recomp_jump(c, 0x41d9c7u); return;
}
__attribute__((noinline)) void fn_0041d9c7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041d9c7 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0041d9cb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d9cc MOV ECX,EAX */
    {   /* 0041d9ce CALL 0x428100 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d9d3u);
        recomp_call(c, 0x428100u);
    }
    c->eip = 0x41d9ceu; recomp_jump(c, 0x41d9d3u); return;
}
__attribute__((noinline)) void fn_0041d9d3(X86 *RECOMP_CTX c) {
    c->eip = 0x41d9d3u; recomp_jump(c, 0x41d9d7u); return;  /* 0041d9d3 JMP 0x41d9d7 */
}
__attribute__((noinline)) void fn_0041d9d5(X86 *RECOMP_CTX c) {
    {   /* 0041d9d5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41d9d5u; recomp_jump(c, 0x41d9d7u); return;
}
__attribute__((noinline)) void fn_0041d9d7(X86 *RECOMP_CTX c) {
    {   /* 0041d9d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041d9d8 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041d9da MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041d9e2 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d9e7u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41d9e2u; recomp_jump(c, 0x41d9e7u); return;
}
__attribute__((noinline)) void fn_0041d9e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041d9e7 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041d9eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d9ec MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d9f3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d9f6 RET 0x4 */
}
__attribute__((noinline)) void fn_0041da00(X86 *RECOMP_CTX c) {
    {   /* 0041da00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041da02 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041da07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041da0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041da0e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041da15 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041da16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041da17 PUSH 0x48 */
        uint32_t v_ = 0x48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041da19 MOV ESI,ECX */
    {   /* 0041da1b CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41da20u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41da1bu; recomp_jump(c, 0x41da20u); return;
}
__attribute__((noinline)) void fn_0041da20(X86 *RECOMP_CTX c) {
    {   /* 0041da20 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41da22u; recomp_jump(c, 0x41da3du); return; }  /* 0041da22 JE 0x41da3d */
    c->eip = 0x41da22u; recomp_jump(c, 0x41da24u); return;
}
__attribute__((noinline)) void fn_0041da24(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041da24 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0041da28 MOV dword ptr [EAX + 0xc],ECX */
    {   /* 0041da2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041da2c MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041da30 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041da37 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041da3a RET 0x4 */
}
__attribute__((noinline)) void fn_0041da3d(X86 *RECOMP_CTX c) {
    {   /* 0041da3d PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041da3f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41da44u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41da3fu; recomp_jump(c, 0x41da44u); return;
}
__attribute__((noinline)) void fn_0041da44(X86 *RECOMP_CTX c) {
    {   /* 0041da44 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041da47 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041da4b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041da4d MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41da55u; recomp_jump(c, 0x41da65u); return; }  /* 0041da55 JE 0x41da65 */
    c->eip = 0x41da55u; recomp_jump(c, 0x41da57u); return;
}
__attribute__((noinline)) void fn_0041da57(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041da57 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0041da5b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041da5c MOV ECX,EAX */
    {   /* 0041da5e CALL 0x428aa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41da63u);
        recomp_call(c, 0x428aa0u);
    }
    c->eip = 0x41da5eu; recomp_jump(c, 0x41da63u); return;
}
__attribute__((noinline)) void fn_0041da63(X86 *RECOMP_CTX c) {
    c->eip = 0x41da63u; recomp_jump(c, 0x41da67u); return;  /* 0041da63 JMP 0x41da67 */
}
__attribute__((noinline)) void fn_0041da65(X86 *RECOMP_CTX c) {
    {   /* 0041da65 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41da65u; recomp_jump(c, 0x41da67u); return;
}
__attribute__((noinline)) void fn_0041da67(X86 *RECOMP_CTX c) {
    {   /* 0041da67 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041da68 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041da6a MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041da72 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41da77u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41da72u; recomp_jump(c, 0x41da77u); return;
}
__attribute__((noinline)) void fn_0041da77(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041da77 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041da7b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041da7c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041da83 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041da86 RET 0x4 */
}
__attribute__((noinline)) void fn_0041dab0(X86 *RECOMP_CTX c) {
    {   /* 0041dab0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dab2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041dab7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041dabd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041dabe MOV dword ptr FS:[0x0],ESP */
    {   /* 0041dac5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dac6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dac7 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041dac9 MOV ESI,ECX */
    {   /* 0041dacb CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dad0u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41dacbu; recomp_jump(c, 0x41dad0u); return;
}
__attribute__((noinline)) void fn_0041dad0(X86 *RECOMP_CTX c) {
    {   /* 0041dad0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41dad2u; recomp_jump(c, 0x41daedu); return; }  /* 0041dad2 JE 0x41daed */
    c->eip = 0x41dad2u; recomp_jump(c, 0x41dad4u); return;
}
__attribute__((noinline)) void fn_0041dad4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041dad4 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0041dad8 MOV dword ptr [EAX + 0xc],ECX */
    {   /* 0041dadb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041dadc MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041dae0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041dae7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041daea RET 0x4 */
}
__attribute__((noinline)) void fn_0041daed(X86 *RECOMP_CTX c) {
    {   /* 0041daed PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041daef CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41daf4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41daefu; recomp_jump(c, 0x41daf4u); return;
}
__attribute__((noinline)) void fn_0041daf4(X86 *RECOMP_CTX c) {
    {   /* 0041daf4 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041daf7 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041dafb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041dafd MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41db05u; recomp_jump(c, 0x41db15u); return; }  /* 0041db05 JE 0x41db15 */
    c->eip = 0x41db05u; recomp_jump(c, 0x41db07u); return;
}
__attribute__((noinline)) void fn_0041db07(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041db07 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0041db0b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041db0c MOV ECX,EAX */
    {   /* 0041db0e CALL 0x428170 */
        c->r[4] -= 4; wr32(c->r[4], 0x41db13u);
        recomp_call(c, 0x428170u);
    }
    c->eip = 0x41db0eu; recomp_jump(c, 0x41db13u); return;
}
__attribute__((noinline)) void fn_0041db13(X86 *RECOMP_CTX c) {
    c->eip = 0x41db13u; recomp_jump(c, 0x41db17u); return;  /* 0041db13 JMP 0x41db17 */
}
__attribute__((noinline)) void fn_0041db15(X86 *RECOMP_CTX c) {
    {   /* 0041db15 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41db15u; recomp_jump(c, 0x41db17u); return;
}
__attribute__((noinline)) void fn_0041db17(X86 *RECOMP_CTX c) {
    {   /* 0041db17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041db18 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041db1a MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041db22 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41db27u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41db22u; recomp_jump(c, 0x41db27u); return;
}
__attribute__((noinline)) void fn_0041db27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041db27 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041db2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041db2c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041db33 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041db36 RET 0x4 */
}
__attribute__((noinline)) void fn_0041db40(X86 *RECOMP_CTX c) {
    {   /* 0041db40 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041db42 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41db47u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41db42u; recomp_jump(c, 0x41db47u); return;
}
__attribute__((noinline)) void fn_0041db47(X86 *RECOMP_CTX c) {
    {   /* 0041db47 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41db49u; recomp_jump(c, 0x41db52u); return; }  /* 0041db49 JE 0x41db52 */
    c->eip = 0x41db49u; recomp_jump(c, 0x41db4bu); return;
}
__attribute__((noinline)) void fn_0041db4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041db4b MOV ECX,dword ptr [ESP + 0x4] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0041db4f MOV dword ptr [EAX + 0x10],ECX */
    c->eip = 0x41db4fu; recomp_jump(c, 0x41db52u); return;
}
__attribute__((noinline)) void fn_0041db52(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041db52 RET 0x4 */
}
__attribute__((noinline)) void fn_0041db60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041db60 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041db66 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041db68 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041db6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041db6e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041db75 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041db76 MOV ESI,ECX */
    c->r[1] = (uint32_t)(rd8((c->r[6] + 0xcu)));  /* 0041db78 MOVZX ECX,byte ptr [ESI + 0xc] */
    {   /* 0041db7c XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041db7e TEST CL,0x20 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41db81u; recomp_jump(c, 0x41db85u); return; }  /* 0041db81 JE 0x41db85 */
    c->eip = 0x41db81u; recomp_jump(c, 0x41db83u); return;
}
__attribute__((noinline)) void fn_0041db83(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041db83 MOV AL,0x1 */
    c->eip = 0x41db83u; recomp_jump(c, 0x41db85u); return;
}
__attribute__((noinline)) void fn_0041db85(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0041db85 MOV CL,byte ptr [ESP + 0x14] */
    {   /* 0041db89 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41db8bu; recomp_jump(c, 0x41dbd8u); return; }  /* 0041db8b JE 0x41dbd8 */
    c->eip = 0x41db8bu; recomp_jump(c, 0x41db8du); return;
}
__attribute__((noinline)) void fn_0041db8d(X86 *RECOMP_CTX c) {
    {   /* 0041db8d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41db8fu; recomp_jump(c, 0x41dbe5u); return; }  /* 0041db8f JNE 0x41dbe5 */
    c->eip = 0x41db8fu; recomp_jump(c, 0x41db91u); return;
}
__attribute__((noinline)) void fn_0041db91(X86 *RECOMP_CTX c) {
    {   /* 0041db91 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041db93 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41db98u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41db93u; recomp_jump(c, 0x41db98u); return;
}
__attribute__((noinline)) void fn_0041db98(X86 *RECOMP_CTX c) {
    {   /* 0041db98 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0041db9b MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0041db9f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0041dba1 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x41dba9u; recomp_jump(c, 0x41dbb4u); return; }  /* 0041dba9 JE 0x41dbb4 */
    c->eip = 0x41dba9u; recomp_jump(c, 0x41dbabu); return;
}
__attribute__((noinline)) void fn_0041dbab(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041dbab MOV ECX,EAX */
    {   /* 0041dbad CALL 0x428210 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dbb2u);
        recomp_call(c, 0x428210u);
    }
    c->eip = 0x41dbadu; recomp_jump(c, 0x41dbb2u); return;
}
__attribute__((noinline)) void fn_0041dbb2(X86 *RECOMP_CTX c) {
    c->eip = 0x41dbb2u; recomp_jump(c, 0x41dbb6u); return;  /* 0041dbb2 JMP 0x41dbb6 */
}
__attribute__((noinline)) void fn_0041dbb4(X86 *RECOMP_CTX c) {
    {   /* 0041dbb4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41dbb4u; recomp_jump(c, 0x41dbb6u); return;
}
__attribute__((noinline)) void fn_0041dbb6(X86 *RECOMP_CTX c) {
    {   /* 0041dbb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041dbb7 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0041dbb9 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0041dbc1 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dbc6u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41dbc1u; recomp_jump(c, 0x41dbc6u); return;
}
__attribute__((noinline)) void fn_0041dbc6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041dbc6 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041dbca MOV dword ptr FS:[0x0],ECX */
    {   /* 0041dbd1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041dbd2 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041dbd5 RET 0x4 */
}
__attribute__((noinline)) void fn_0041dbd8(X86 *RECOMP_CTX c) {
    {   /* 0041dbd8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41dbdau; recomp_jump(c, 0x41dbe5u); return; }  /* 0041dbda JE 0x41dbe5 */
    c->eip = 0x41dbdau; recomp_jump(c, 0x41dbdcu); return;
}
__attribute__((noinline)) void fn_0041dbdc(X86 *RECOMP_CTX c) {
    {   /* 0041dbdc PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041dbde MOV ECX,ESI */
    {   /* 0041dbe0 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dbe5u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41dbe0u; recomp_jump(c, 0x41dbe5u); return;
}
__attribute__((noinline)) void fn_0041dbe5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041dbe5 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041dbe9 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041dbf0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041dbf1 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041dbf4 RET 0x4 */
}
__attribute__((noinline)) void fn_0041dc00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041dc00 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041dc06 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dc08 PUSH 0x975966 */
        uint32_t v_ = 0x975966u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dc0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0041dc0e MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0041dc12 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041dc14 MOV dword ptr FS:[0x0],ESP */
    {   /* 0041dc1b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041dc1c MOV ESI,ECX */
    c->r[1] = (uint32_t)(rd8((c->r[6] + 0xbu)));  /* 0041dc1e MOVZX ECX,byte ptr [ESI + 0xb] */
    if (c->eflags_zf) { c->eip = 0x41dc22u; recomp_jump(c, 0x41dc8cu); return; }  /* 0041dc22 JE 0x41dc8c */
    c->eip = 0x41dc22u; recomp_jump(c, 0x41dc24u); return;
}
__attribute__((noinline)) void fn_0041dc24(X86 *RECOMP_CTX c) {
    {   /* 0041dc24 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041dc26 TEST CL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41dc29u; recomp_jump(c, 0x41dc2du); return; }  /* 0041dc29 JE 0x41dc2d */
    c->eip = 0x41dc29u; recomp_jump(c, 0x41dc2bu); return;
}
__attribute__((noinline)) void fn_0041dc2b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041dc2b MOV AL,0x1 */
    c->eip = 0x41dc2bu; recomp_jump(c, 0x41dc2du); return;
}
__attribute__((noinline)) void fn_0041dc2d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0041dc2d MOV CL,byte ptr [ESP + 0x14] */
    {   /* 0041dc31 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41dc33u; recomp_jump(c, 0x41dc84u); return; }  /* 0041dc33 JE 0x41dc84 */
    c->eip = 0x41dc33u; recomp_jump(c, 0x41dc35u); return;
}
__attribute__((noinline)) void fn_0041dc35(X86 *RECOMP_CTX c) {
    {   /* 0041dc35 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41dc37u; recomp_jump(c, 0x41dcd1u); return; }  /* 0041dc37 JNE 0x41dcd1 */
    c->eip = 0x41dc37u; recomp_jump(c, 0x41dc3du); return;
}
__attribute__((noinline)) void fn_0041dc3d(X86 *RECOMP_CTX c) {
    {   /* 0041dc3d PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dc3f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dc44u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41dc3fu; recomp_jump(c, 0x41dc44u); return;
}
__attribute__((noinline)) void fn_0041dc44(X86 *RECOMP_CTX c) {
    {   /* 0041dc44 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0041dc47 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0041dc4b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0041dc4d MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x41dc55u; recomp_jump(c, 0x41dc60u); return; }  /* 0041dc55 JE 0x41dc60 */
    c->eip = 0x41dc55u; recomp_jump(c, 0x41dc57u); return;
}
__attribute__((noinline)) void fn_0041dc57(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041dc57 MOV ECX,EAX */
    {   /* 0041dc59 CALL 0x428270 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dc5eu);
        recomp_call(c, 0x428270u);
    }
    c->eip = 0x41dc59u; recomp_jump(c, 0x41dc5eu); return;
}
__attribute__((noinline)) void fn_0041dc5e(X86 *RECOMP_CTX c) {
    c->eip = 0x41dc5eu; recomp_jump(c, 0x41dc62u); return;  /* 0041dc5e JMP 0x41dc62 */
}
__attribute__((noinline)) void fn_0041dc60(X86 *RECOMP_CTX c) {
    {   /* 0041dc60 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41dc60u; recomp_jump(c, 0x41dc62u); return;
}
__attribute__((noinline)) void fn_0041dc62(X86 *RECOMP_CTX c) {
    {   /* 0041dc62 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041dc63 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0041dc65 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0041dc6d CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dc72u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41dc6du; recomp_jump(c, 0x41dc72u); return;
}
__attribute__((noinline)) void fn_0041dc72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041dc72 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041dc76 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041dc7d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041dc7e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0041dc81 RET 0x8 */
}
__attribute__((noinline)) void fn_0041dc84(X86 *RECOMP_CTX c) {
    {   /* 0041dc84 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41dc86u; recomp_jump(c, 0x41dcd1u); return; }  /* 0041dc86 JE 0x41dcd1 */
    c->eip = 0x41dc86u; recomp_jump(c, 0x41dc88u); return;
}
__attribute__((noinline)) void fn_0041dc88(X86 *RECOMP_CTX c) {
    {   /* 0041dc88 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x41dc8au; recomp_jump(c, 0x41dccau); return;  /* 0041dc8a JMP 0x41dcca */
}
__attribute__((noinline)) void fn_0041dc8c(X86 *RECOMP_CTX c) {
    {   /* 0041dc8c XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041dc8e TEST CL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41dc91u; recomp_jump(c, 0x41dc95u); return; }  /* 0041dc91 JE 0x41dc95 */
    c->eip = 0x41dc91u; recomp_jump(c, 0x41dc93u); return;
}
__attribute__((noinline)) void fn_0041dc93(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041dc93 MOV AL,0x1 */
    c->eip = 0x41dc93u; recomp_jump(c, 0x41dc95u); return;
}
__attribute__((noinline)) void fn_0041dc95(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0041dc95 MOV CL,byte ptr [ESP + 0x14] */
    {   /* 0041dc99 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41dc9bu; recomp_jump(c, 0x41dcc4u); return; }  /* 0041dc9b JE 0x41dcc4 */
    c->eip = 0x41dc9bu; recomp_jump(c, 0x41dc9du); return;
}
__attribute__((noinline)) void fn_0041dc9d(X86 *RECOMP_CTX c) {
    {   /* 0041dc9d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41dc9fu; recomp_jump(c, 0x41dcd1u); return; }  /* 0041dc9f JNE 0x41dcd1 */
    c->eip = 0x41dc9fu; recomp_jump(c, 0x41dca1u); return;
}
__attribute__((noinline)) void fn_0041dca1(X86 *RECOMP_CTX c) {
    {   /* 0041dca1 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dca3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dca8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41dca3u; recomp_jump(c, 0x41dca8u); return;
}
__attribute__((noinline)) void fn_0041dca8(X86 *RECOMP_CTX c) {
    {   /* 0041dca8 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0041dcab MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0041dcaf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 0041dcb1 MOV dword ptr [ESP + 0xc],0x1 */
    if (c->eflags_zf) { c->eip = 0x41dcb9u; recomp_jump(c, 0x41dc60u); return; }  /* 0041dcb9 JE 0x41dc60 */
    c->eip = 0x41dcb9u; recomp_jump(c, 0x41dcbbu); return;
}
__attribute__((noinline)) void fn_0041dcbb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041dcbb MOV ECX,EAX */
    {   /* 0041dcbd CALL 0x428230 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dcc2u);
        recomp_call(c, 0x428230u);
    }
    c->eip = 0x41dcbdu; recomp_jump(c, 0x41dcc2u); return;
}
__attribute__((noinline)) void fn_0041dcc2(X86 *RECOMP_CTX c) {
    c->eip = 0x41dcc2u; recomp_jump(c, 0x41dc62u); return;  /* 0041dcc2 JMP 0x41dc62 */
}
__attribute__((noinline)) void fn_0041dcc4(X86 *RECOMP_CTX c) {
    {   /* 0041dcc4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41dcc6u; recomp_jump(c, 0x41dcd1u); return; }  /* 0041dcc6 JE 0x41dcd1 */
    c->eip = 0x41dcc6u; recomp_jump(c, 0x41dcc8u); return;
}
__attribute__((noinline)) void fn_0041dcc8(X86 *RECOMP_CTX c) {
    {   /* 0041dcc8 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x41dcc8u; recomp_jump(c, 0x41dccau); return;
}
__attribute__((noinline)) void fn_0041dcca(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0041dcca MOV ECX,ESI */
    {   /* 0041dccc CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dcd1u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41dcccu; recomp_jump(c, 0x41dcd1u); return;
}
__attribute__((noinline)) void fn_0041dcd1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041dcd1 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041dcd5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041dcdc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041dcdd ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0041dce0 RET 0x8 */
}
__attribute__((noinline)) void fn_0041dcf0(X86 *RECOMP_CTX c) {
    {   /* 0041dcf0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dcf2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041dcf7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041dcfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041dcfe MOV dword ptr FS:[0x0],ESP */
    {   /* 0041dd05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dd06 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041dd07 MOV ESI,ECX */
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x12u)));  /* 0041dd09 MOVZX EAX,byte ptr [ESI + 0x12] */
    {   /* 0041dd0d TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41dd0fu; recomp_jump(c, 0x41dd46u); return; }  /* 0041dd0f JNE 0x41dd46 */
    c->eip = 0x41dd0fu; recomp_jump(c, 0x41dd11u); return;
}
__attribute__((noinline)) void fn_0041dd11(X86 *RECOMP_CTX c) {
    {   /* 0041dd11 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dd13 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dd18u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41dd13u; recomp_jump(c, 0x41dd18u); return;
}
__attribute__((noinline)) void fn_0041dd18(X86 *RECOMP_CTX c) {
    {   /* 0041dd18 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041dd1b MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041dd1f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041dd21 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41dd29u; recomp_jump(c, 0x41dd34u); return; }  /* 0041dd29 JE 0x41dd34 */
    c->eip = 0x41dd29u; recomp_jump(c, 0x41dd2bu); return;
}
__attribute__((noinline)) void fn_0041dd2b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041dd2b MOV ECX,EAX */
    {   /* 0041dd2d CALL 0x428250 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dd32u);
        recomp_call(c, 0x428250u);
    }
    c->eip = 0x41dd2du; recomp_jump(c, 0x41dd32u); return;
}
__attribute__((noinline)) void fn_0041dd32(X86 *RECOMP_CTX c) {
    c->eip = 0x41dd32u; recomp_jump(c, 0x41dd36u); return;  /* 0041dd32 JMP 0x41dd36 */
}
__attribute__((noinline)) void fn_0041dd34(X86 *RECOMP_CTX c) {
    {   /* 0041dd34 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41dd34u; recomp_jump(c, 0x41dd36u); return;
}
__attribute__((noinline)) void fn_0041dd36(X86 *RECOMP_CTX c) {
    {   /* 0041dd36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041dd37 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041dd39 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041dd41 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dd46u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41dd41u; recomp_jump(c, 0x41dd46u); return;
}
__attribute__((noinline)) void fn_0041dd46(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041dd46 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041dd4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041dd4b MOV dword ptr FS:[0x0],ECX */
    {   /* 0041dd52 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041dd55 RET */
}
__attribute__((noinline)) void fn_0041dd60(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x12u))) & 0xffu);  /* 0041dd60 MOV AL,byte ptr [ECX + 0x12] */
    {   /* 0041dd63 AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041dd65 RET */
}
__attribute__((noinline)) void fn_0041dd70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041dd70 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041dd76 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dd78 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dd7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041dd7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041dd85 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041dd86 MOV ESI,ECX */
    c->r[1] = (uint32_t)(rd8((c->r[6] + 0x10u)));  /* 0041dd88 MOVZX ECX,byte ptr [ESI + 0x10] */
    {   /* 0041dd8c XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041dd8e TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x41dd90u; recomp_jump(c, 0x41dd94u); return; }  /* 0041dd90 JNS 0x41dd94 */
    c->eip = 0x41dd90u; recomp_jump(c, 0x41dd92u); return;
}
__attribute__((noinline)) void fn_0041dd92(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041dd92 MOV AL,0x1 */
    c->eip = 0x41dd92u; recomp_jump(c, 0x41dd94u); return;
}
__attribute__((noinline)) void fn_0041dd94(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0041dd94 MOV CL,byte ptr [ESP + 0x14] */
    {   /* 0041dd98 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41dd9au; recomp_jump(c, 0x41dde7u); return; }  /* 0041dd9a JE 0x41dde7 */
    c->eip = 0x41dd9au; recomp_jump(c, 0x41dd9cu); return;
}
__attribute__((noinline)) void fn_0041dd9c(X86 *RECOMP_CTX c) {
    {   /* 0041dd9c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41dd9eu; recomp_jump(c, 0x41ddf4u); return; }  /* 0041dd9e JNE 0x41ddf4 */
    c->eip = 0x41dd9eu; recomp_jump(c, 0x41dda0u); return;
}
__attribute__((noinline)) void fn_0041dda0(X86 *RECOMP_CTX c) {
    {   /* 0041dda0 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dda2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dda7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41dda2u; recomp_jump(c, 0x41dda7u); return;
}
__attribute__((noinline)) void fn_0041dda7(X86 *RECOMP_CTX c) {
    {   /* 0041dda7 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0041ddaa MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0041ddae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0041ddb0 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x41ddb8u; recomp_jump(c, 0x41ddc3u); return; }  /* 0041ddb8 JE 0x41ddc3 */
    c->eip = 0x41ddb8u; recomp_jump(c, 0x41ddbau); return;
}
__attribute__((noinline)) void fn_0041ddba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041ddba MOV ECX,EAX */
    {   /* 0041ddbc CALL 0x428290 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ddc1u);
        recomp_call(c, 0x428290u);
    }
    c->eip = 0x41ddbcu; recomp_jump(c, 0x41ddc1u); return;
}
__attribute__((noinline)) void fn_0041ddc1(X86 *RECOMP_CTX c) {
    c->eip = 0x41ddc1u; recomp_jump(c, 0x41ddc5u); return;  /* 0041ddc1 JMP 0x41ddc5 */
}
__attribute__((noinline)) void fn_0041ddc3(X86 *RECOMP_CTX c) {
    {   /* 0041ddc3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41ddc3u; recomp_jump(c, 0x41ddc5u); return;
}
__attribute__((noinline)) void fn_0041ddc5(X86 *RECOMP_CTX c) {
    {   /* 0041ddc5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041ddc6 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0041ddc8 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0041ddd0 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ddd5u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41ddd0u; recomp_jump(c, 0x41ddd5u); return;
}
__attribute__((noinline)) void fn_0041ddd5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041ddd5 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ddd9 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041dde0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041dde1 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041dde4 RET 0x4 */
}
__attribute__((noinline)) void fn_0041dde7(X86 *RECOMP_CTX c) {
    {   /* 0041dde7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41dde9u; recomp_jump(c, 0x41ddf4u); return; }  /* 0041dde9 JE 0x41ddf4 */
    c->eip = 0x41dde9u; recomp_jump(c, 0x41ddebu); return;
}
__attribute__((noinline)) void fn_0041ddeb(X86 *RECOMP_CTX c) {
    {   /* 0041ddeb PUSH 0x47 */
        uint32_t v_ = 0x47u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041dded MOV ECX,ESI */
    {   /* 0041ddef CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ddf4u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41ddefu; recomp_jump(c, 0x41ddf4u); return;
}
__attribute__((noinline)) void fn_0041ddf4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041ddf4 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ddf8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ddff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041de00 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041de03 RET 0x4 */
}
__attribute__((noinline)) void fn_0041de10(X86 *RECOMP_CTX c) {
    {   /* 0041de10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041de12 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041de17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041de1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041de1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041de25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041de26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041de27 PUSH 0x52 */
        uint32_t v_ = 0x52u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041de29 MOV ESI,ECX */
    {   /* 0041de2b CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41de30u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41de2bu; recomp_jump(c, 0x41de30u); return;
}
__attribute__((noinline)) void fn_0041de30(X86 *RECOMP_CTX c) {
    {   /* 0041de30 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41de32u; recomp_jump(c, 0x41de80u); return; }  /* 0041de32 JNE 0x41de80 */
    c->eip = 0x41de32u; recomp_jump(c, 0x41de34u); return;
}
__attribute__((noinline)) void fn_0041de34(X86 *RECOMP_CTX c) {
    {   /* 0041de34 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041de36 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41de3bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41de36u; recomp_jump(c, 0x41de3bu); return;
}
__attribute__((noinline)) void fn_0041de3b(X86 *RECOMP_CTX c) {
    {   /* 0041de3b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041de3e MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041de42 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041de44 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41de4cu; recomp_jump(c, 0x41de5cu); return; }  /* 0041de4c JE 0x41de5c */
    c->eip = 0x41de4cu; recomp_jump(c, 0x41de4eu); return;
}
__attribute__((noinline)) void fn_0041de4e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041de4e MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0041de52 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041de53 MOV ECX,EAX */
    {   /* 0041de55 CALL 0x4282b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41de5au);
        recomp_call(c, 0x4282b0u);
    }
    c->eip = 0x41de55u; recomp_jump(c, 0x41de5au); return;
}
__attribute__((noinline)) void fn_0041de5a(X86 *RECOMP_CTX c) {
    c->eip = 0x41de5au; recomp_jump(c, 0x41de5eu); return;  /* 0041de5a JMP 0x41de5e */
}
__attribute__((noinline)) void fn_0041de5c(X86 *RECOMP_CTX c) {
    {   /* 0041de5c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41de5cu; recomp_jump(c, 0x41de5eu); return;
}
__attribute__((noinline)) void fn_0041de5e(X86 *RECOMP_CTX c) {
    {   /* 0041de5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041de5f MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041de61 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041de69 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41de6eu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41de69u; recomp_jump(c, 0x41de6eu); return;
}
__attribute__((noinline)) void fn_0041de6e(X86 *RECOMP_CTX c) {
    {   /* 0041de6e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041de6f MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041de73 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041de7a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041de7d RET 0x4 */
}
__attribute__((noinline)) void fn_0041de80(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041de80 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041de84 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0041de88 MOV dword ptr [EAX + 0xc],EDX */
    {   /* 0041de8b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041de8c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041de93 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041de96 RET 0x4 */
}
__attribute__((noinline)) void fn_0041dea0(X86 *RECOMP_CTX c) {
    {   /* 0041dea0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dea2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041dea7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041dead PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041deae MOV dword ptr FS:[0x0],ESP */
    {   /* 0041deb5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041deb6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041deb7 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041deb9 MOV ESI,ECX */
    {   /* 0041debb CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dec0u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41debbu; recomp_jump(c, 0x41dec0u); return;
}
__attribute__((noinline)) void fn_0041dec0(X86 *RECOMP_CTX c) {
    {   /* 0041dec0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41dec2u; recomp_jump(c, 0x41df1fu); return; }  /* 0041dec2 JNE 0x41df1f */
    c->eip = 0x41dec2u; recomp_jump(c, 0x41dec4u); return;
}
__attribute__((noinline)) void fn_0041dec4(X86 *RECOMP_CTX c) {
    {   /* 0041dec4 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dec6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41decbu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41dec6u; recomp_jump(c, 0x41decbu); return;
}
__attribute__((noinline)) void fn_0041decb(X86 *RECOMP_CTX c) {
    {   /* 0041decb ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041dece MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041ded2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041ded4 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41dedcu; recomp_jump(c, 0x41defbu); return; }  /* 0041dedc JE 0x41defb */
    c->eip = 0x41dedcu; recomp_jump(c, 0x41dedeu); return;
}
__attribute__((noinline)) void fn_0041dede(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0041dede MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0041dee2 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0041dee6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0041dee7 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0041deeb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0041deec MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0041def0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041def1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041def2 MOV ECX,EAX */
    {   /* 0041def4 CALL 0x4292d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41def9u);
        recomp_call(c, 0x4292d0u);
    }
    c->eip = 0x41def4u; recomp_jump(c, 0x41def9u); return;
}
__attribute__((noinline)) void fn_0041def9(X86 *RECOMP_CTX c) {
    c->eip = 0x41def9u; recomp_jump(c, 0x41defdu); return;  /* 0041def9 JMP 0x41defd */
}
__attribute__((noinline)) void fn_0041defb(X86 *RECOMP_CTX c) {
    {   /* 0041defb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41defbu; recomp_jump(c, 0x41defdu); return;
}
__attribute__((noinline)) void fn_0041defd(X86 *RECOMP_CTX c) {
    {   /* 0041defd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041defe MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041df00 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041df08 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41df0du);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41df08u; recomp_jump(c, 0x41df0du); return;
}
__attribute__((noinline)) void fn_0041df0d(X86 *RECOMP_CTX c) {
    {   /* 0041df0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041df0e MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041df12 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041df19 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0041df1c RET 0x10 */
}
__attribute__((noinline)) void fn_0041df1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041df1f MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0041df23 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41df25u; recomp_jump(c, 0x41df2bu); return; }  /* 0041df25 JNE 0x41df2b */
    c->eip = 0x41df25u; recomp_jump(c, 0x41df27u); return;
}
__attribute__((noinline)) void fn_0041df27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0041df27 MOV ECX,dword ptr [ESP + 0x1c] */
    c->eip = 0x41df27u; recomp_jump(c, 0x41df2bu); return;
}
__attribute__((noinline)) void fn_0041df2b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0041df2b MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0041df2f MOV dword ptr [EAX + 0xc],ECX */
    c->r[1] = rd32(c->r[2]);  /* 0041df32 MOV ECX,dword ptr [EDX] */
    {   /* 0041df34 ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0041df37 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0041df39 MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0041df3c MOV dword ptr [EAX + 0x4],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0041df3f MOV EDX,dword ptr [EDX + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041df42 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0041df46 MOV dword ptr [EAX + 0x8],EDX */
    {   /* 0041df49 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041df4a MOV dword ptr FS:[0x0],ECX */
    {   /* 0041df51 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0041df54 RET 0x10 */
}
__attribute__((noinline)) void fn_0041df60(X86 *RECOMP_CTX c) {
    {   /* 0041df60 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041df62 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41df67u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41df62u; recomp_jump(c, 0x41df67u); return;
}
__attribute__((noinline)) void fn_0041df67(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041df67 RET */
}
__attribute__((noinline)) void fn_0041df70(X86 *RECOMP_CTX c) {
    {   /* 0041df70 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041df72 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41df77u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41df72u; recomp_jump(c, 0x41df77u); return;
}
__attribute__((noinline)) void fn_0041df77(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041df77 RET */
}
__attribute__((noinline)) void fn_0041df80(X86 *RECOMP_CTX c) {
    {   /* 0041df80 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041df82 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41df87u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41df82u; recomp_jump(c, 0x41df87u); return;
}
__attribute__((noinline)) void fn_0041df87(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041df87 RET */
}
__attribute__((noinline)) void fn_0041dfa0(X86 *RECOMP_CTX c) {
    {   /* 0041dfa0 PUSH 0x31 */
        uint32_t v_ = 0x31u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dfa2 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dfa7u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41dfa2u; recomp_jump(c, 0x41dfa7u); return;
}
__attribute__((noinline)) void fn_0041dfa7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041dfa7 RET */
}
__attribute__((noinline)) void fn_0041dfb0(X86 *RECOMP_CTX c) {
    {   /* 0041dfb0 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dfb2 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dfb7u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41dfb2u; recomp_jump(c, 0x41dfb7u); return;
}
__attribute__((noinline)) void fn_0041dfb7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041dfb7 RET */
}
__attribute__((noinline)) void fn_0041dfc0(X86 *RECOMP_CTX c) {
    {   /* 0041dfc0 PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dfc2 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dfc7u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41dfc2u; recomp_jump(c, 0x41dfc7u); return;
}
__attribute__((noinline)) void fn_0041dfc7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041dfc7 RET */
}
__attribute__((noinline)) void fn_0041dfd0(X86 *RECOMP_CTX c) {
    {   /* 0041dfd0 PUSH 0x27 */
        uint32_t v_ = 0x27u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dfd2 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dfd7u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41dfd2u; recomp_jump(c, 0x41dfd7u); return;
}
__attribute__((noinline)) void fn_0041dfd7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041dfd7 RET */
}
__attribute__((noinline)) void fn_0041dfe0(X86 *RECOMP_CTX c) {
    {   /* 0041dfe0 PUSH 0x2b */
        uint32_t v_ = 0x2bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dfe2 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dfe7u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41dfe2u; recomp_jump(c, 0x41dfe7u); return;
}
__attribute__((noinline)) void fn_0041dfe7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041dfe7 RET */
}
__attribute__((noinline)) void fn_0041dff0(X86 *RECOMP_CTX c) {
    {   /* 0041dff0 PUSH 0x2a */
        uint32_t v_ = 0x2au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041dff2 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41dff7u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41dff2u; recomp_jump(c, 0x41dff7u); return;
}
__attribute__((noinline)) void fn_0041dff7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041dff7 RET */
}
__attribute__((noinline)) void fn_0041e000(X86 *RECOMP_CTX c) {
    {   /* 0041e000 PUSH 0x2d */
        uint32_t v_ = 0x2du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e002 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e007u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41e002u; recomp_jump(c, 0x41e007u); return;
}
__attribute__((noinline)) void fn_0041e007(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e007 RET */
}
__attribute__((noinline)) void fn_0041e010(X86 *RECOMP_CTX c) {
    {   /* 0041e010 PUSH 0x2e */
        uint32_t v_ = 0x2eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e012 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e017u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41e012u; recomp_jump(c, 0x41e017u); return;
}
__attribute__((noinline)) void fn_0041e017(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e017 RET */
}
__attribute__((noinline)) void fn_0041e020(X86 *RECOMP_CTX c) {
    {   /* 0041e020 PUSH 0x2f */
        uint32_t v_ = 0x2fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e022 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e027u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41e022u; recomp_jump(c, 0x41e027u); return;
}
__attribute__((noinline)) void fn_0041e027(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e027 RET */
}
__attribute__((noinline)) void fn_0041e030(X86 *RECOMP_CTX c) {
    {   /* 0041e030 PUSH 0x48 */
        uint32_t v_ = 0x48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e032 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e037u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41e032u; recomp_jump(c, 0x41e037u); return;
}
__attribute__((noinline)) void fn_0041e037(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e037 RET */
}
__attribute__((noinline)) void fn_0041e040(X86 *RECOMP_CTX c) {
    {   /* 0041e040 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e042 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e047u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e042u; recomp_jump(c, 0x41e047u); return;
}
__attribute__((noinline)) void fn_0041e047(X86 *RECOMP_CTX c) {
    {   /* 0041e047 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e049u; recomp_jump(c, 0x41e052u); return; }  /* 0041e049 JE 0x41e052 */
    c->eip = 0x41e049u; recomp_jump(c, 0x41e04bu); return;
}
__attribute__((noinline)) void fn_0041e04b(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x10u), (uint32_t)(0x0u));  /* 0041e04b MOV dword ptr [EAX + 0x10],0x0 */
    c->eip = 0x41e04bu; recomp_jump(c, 0x41e052u); return;
}
__attribute__((noinline)) void fn_0041e052(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e052 RET */
}
__attribute__((noinline)) void fn_0041e060(X86 *RECOMP_CTX c) {
    {   /* 0041e060 PUSH 0x37 */
        uint32_t v_ = 0x37u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e062 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e067u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41e062u; recomp_jump(c, 0x41e067u); return;
}
__attribute__((noinline)) void fn_0041e067(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e067 RET */
}
__attribute__((noinline)) void fn_0041e070(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0041e070 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0041e074 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(0x1cu));  /* 0041e076 MOV dword ptr [ESP + 0x4],0x1c */
    if (!c->eflags_zf) { c->eip = 0x41e07eu; recomp_jump(c, 0x41e088u); return; }  /* 0041e07e JNE 0x41e088 */
    c->eip = 0x41e07eu; recomp_jump(c, 0x41e080u); return;
}
__attribute__((noinline)) void fn_0041e080(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x1bu));  /* 0041e080 MOV dword ptr [ESP + 0x4],0x1b */
    c->eip = 0x41e080u; recomp_jump(c, 0x41e088u); return;
}
__attribute__((noinline)) void fn_0041e088(X86 *RECOMP_CTX c) {
    c->eip = 0x41e088u; recomp_jump(c, 0x41cc60u); return;  /* 0041e088 JMP 0x41cc60 */
}
__attribute__((noinline)) void fn_0041e090(X86 *RECOMP_CTX c) {
    {   /* 0041e090 PUSH 0x47 */
        uint32_t v_ = 0x47u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e092 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e097u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41e092u; recomp_jump(c, 0x41e097u); return;
}
__attribute__((noinline)) void fn_0041e097(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e097 RET */
}
__attribute__((noinline)) void fn_0041e0a0(X86 *RECOMP_CTX c) {
    {   /* 0041e0a0 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e0a2 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e0a7u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41e0a2u; recomp_jump(c, 0x41e0a7u); return;
}
__attribute__((noinline)) void fn_0041e0a7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e0a7 RET */
}
__attribute__((noinline)) void fn_0041e0b0(X86 *RECOMP_CTX c) {
    {   /* 0041e0b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e0b1 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041e0b3 MOV ESI,ECX */
    {   /* 0041e0b5 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e0bau);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e0b5u; recomp_jump(c, 0x41e0bau); return;
}
__attribute__((noinline)) void fn_0041e0ba(X86 *RECOMP_CTX c) {
    {   /* 0041e0ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e0bcu; recomp_jump(c, 0x41e0cau); return; }  /* 0041e0bc JNE 0x41e0ca */
    c->eip = 0x41e0bcu; recomp_jump(c, 0x41e0beu); return;
}
__attribute__((noinline)) void fn_0041e0be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0041e0be MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0041e0c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041e0c3 MOV ECX,ESI */
    {   /* 0041e0c5 CALL 0x41d520 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e0cau);
        recomp_call(c, 0x41d520u);
    }
    c->eip = 0x41e0c5u; recomp_jump(c, 0x41e0cau); return;
}
__attribute__((noinline)) void fn_0041e0ca(X86 *RECOMP_CTX c) {
    {   /* 0041e0ca ADD EAX,0x18 */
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
    c->r[1] = c->r[0];  /* 0041e0cd MOV ECX,EAX */
    c->r[6] = rd32(c->r[1]);  /* 0041e0cf MOV ESI,dword ptr [ECX] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0041e0d1 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = c->r[0];  /* 0041e0d5 MOV EDX,EAX */
    wr32(c->r[2], (uint32_t)(c->r[6]));  /* 0041e0d7 MOV dword ptr [EDX],ESI */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0041e0d9 MOV ESI,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[6]));  /* 0041e0dc MOV dword ptr [EDX + 0x4],ESI */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0041e0df MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0041e0e2 MOV dword ptr [EDX + 0x8],ECX */
    {   /* 0041e0e5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0041e0e6 RET 0x8 */
}
__attribute__((noinline)) void fn_0041e0f0(X86 *RECOMP_CTX c) {
    {   /* 0041e0f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e0f1 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041e0f3 MOV ESI,ECX */
    {   /* 0041e0f5 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e0fau);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e0f5u; recomp_jump(c, 0x41e0fau); return;
}
__attribute__((noinline)) void fn_0041e0fa(X86 *RECOMP_CTX c) {
    {   /* 0041e0fa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e0fcu; recomp_jump(c, 0x41e10au); return; }  /* 0041e0fc JNE 0x41e10a */
    c->eip = 0x41e0fcu; recomp_jump(c, 0x41e0feu); return;
}
__attribute__((noinline)) void fn_0041e0fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0041e0fe MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0041e102 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041e103 MOV ECX,ESI */
    {   /* 0041e105 CALL 0x41d520 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e10au);
        recomp_call(c, 0x41d520u);
    }
    c->eip = 0x41e105u; recomp_jump(c, 0x41e10au); return;
}
__attribute__((noinline)) void fn_0041e10a(X86 *RECOMP_CTX c) {
    {   /* 0041e10a ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    c->r[1] = c->r[0];  /* 0041e10d MOV ECX,EAX */
    c->r[6] = rd32(c->r[1]);  /* 0041e10f MOV ESI,dword ptr [ECX] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0041e111 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = c->r[0];  /* 0041e115 MOV EDX,EAX */
    wr32(c->r[2], (uint32_t)(c->r[6]));  /* 0041e117 MOV dword ptr [EDX],ESI */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0041e119 MOV ESI,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[6]));  /* 0041e11c MOV dword ptr [EDX + 0x4],ESI */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0041e11f MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0041e122 MOV dword ptr [EDX + 0x8],ECX */
    {   /* 0041e125 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0041e126 RET 0x8 */
}
__attribute__((noinline)) void fn_0041e130(X86 *RECOMP_CTX c) {
    {   /* 0041e130 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e131 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e132 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041e134 MOV ESI,ECX */
    {   /* 0041e136 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e13bu);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e136u; recomp_jump(c, 0x41e13bu); return;
}
__attribute__((noinline)) void fn_0041e13b(X86 *RECOMP_CTX c) {
    {   /* 0041e13b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e13du; recomp_jump(c, 0x41e14bu); return; }  /* 0041e13d JNE 0x41e14b */
    c->eip = 0x41e13du; recomp_jump(c, 0x41e13fu); return;
}
__attribute__((noinline)) void fn_0041e13f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0041e13f MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0041e143 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041e144 MOV ECX,ESI */
    {   /* 0041e146 CALL 0x41d520 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e14bu);
        recomp_call(c, 0x41d520u);
    }
    c->eip = 0x41e146u; recomp_jump(c, 0x41e14bu); return;
}
__attribute__((noinline)) void fn_0041e14b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0041e14b MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041e14f MOV EDX,dword ptr [ESP + 0x18] */
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0041e153 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 0041e157 ADD EAX,0x18 */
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
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0041e15a MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0041e15c MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 0041e15f MOV dword ptr [EAX + 0x8],ESI */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0041e162 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[7] = c->r[0];  /* 0041e166 MOV EDI,EAX */
    wr32(c->r[7], (uint32_t)(c->r[1]));  /* 0041e168 MOV dword ptr [EDI],ECX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[2]));  /* 0041e16a MOV dword ptr [EDI + 0x4],EDX */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0041e16d MOV dword ptr [EDI + 0x8],ESI */
    {   /* 0041e170 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041e171 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0041e172 RET 0x14 */
}
__attribute__((noinline)) void fn_0041e180(X86 *RECOMP_CTX c) {
    {   /* 0041e180 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e181 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e182 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041e184 MOV ESI,ECX */
    {   /* 0041e186 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e18bu);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e186u; recomp_jump(c, 0x41e18bu); return;
}
__attribute__((noinline)) void fn_0041e18b(X86 *RECOMP_CTX c) {
    {   /* 0041e18b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e18du; recomp_jump(c, 0x41e19bu); return; }  /* 0041e18d JNE 0x41e19b */
    c->eip = 0x41e18du; recomp_jump(c, 0x41e18fu); return;
}
__attribute__((noinline)) void fn_0041e18f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0041e18f MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0041e193 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041e194 MOV ECX,ESI */
    {   /* 0041e196 CALL 0x41d520 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e19bu);
        recomp_call(c, 0x41d520u);
    }
    c->eip = 0x41e196u; recomp_jump(c, 0x41e19bu); return;
}
__attribute__((noinline)) void fn_0041e19b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0041e19b MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041e19f MOV EDX,dword ptr [ESP + 0x18] */
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0041e1a3 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 0041e1a7 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0041e1aa MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0041e1ac MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 0041e1af MOV dword ptr [EAX + 0x8],ESI */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0041e1b2 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[7] = c->r[0];  /* 0041e1b6 MOV EDI,EAX */
    wr32(c->r[7], (uint32_t)(c->r[1]));  /* 0041e1b8 MOV dword ptr [EDI],ECX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[2]));  /* 0041e1ba MOV dword ptr [EDI + 0x4],EDX */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0041e1bd MOV dword ptr [EDI + 0x8],ESI */
    {   /* 0041e1c0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041e1c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0041e1c2 RET 0x14 */
}
__attribute__((noinline)) void fn_0041e1d0(X86 *RECOMP_CTX c) {
    {   /* 0041e1d0 PUSH 0x53 */
        uint32_t v_ = 0x53u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e1d2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e1d7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e1d2u; recomp_jump(c, 0x41e1d7u); return;
}
__attribute__((noinline)) void fn_0041e1d7(X86 *RECOMP_CTX c) {
    {   /* 0041e1d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e1d9u; recomp_jump(c, 0x41e1dfu); return; }  /* 0041e1d9 JE 0x41e1df */
    c->eip = 0x41e1d9u; recomp_jump(c, 0x41e1dbu); return;
}
__attribute__((noinline)) void fn_0041e1db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041e1db MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e1de RET */
}
__attribute__((noinline)) void fn_0041e1df(X86 *RECOMP_CTX c) {
    {   /* 0041e1df XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e1e1 RET */
}
__attribute__((noinline)) void fn_0041e1f0(X86 *RECOMP_CTX c) {
    {   /* 0041e1f0 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e1f2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e1f7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e1f2u; recomp_jump(c, 0x41e1f7u); return;
}
__attribute__((noinline)) void fn_0041e1f7(X86 *RECOMP_CTX c) {
    {   /* 0041e1f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e1f9u; recomp_jump(c, 0x41e200u); return; }  /* 0041e1f9 JE 0x41e200 */
    c->eip = 0x41e1f9u; recomp_jump(c, 0x41e1fbu); return;
}
__attribute__((noinline)) void fn_0041e1fb(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0xcu)));  /* 0041e1fb MOVZX EAX,byte ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e1ff RET */
}
__attribute__((noinline)) void fn_0041e200(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0041e200 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e205 RET */
}
__attribute__((noinline)) void fn_0041e210(X86 *RECOMP_CTX c) {
    {   /* 0041e210 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e212 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e217u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e212u; recomp_jump(c, 0x41e217u); return;
}
__attribute__((noinline)) void fn_0041e217(X86 *RECOMP_CTX c) {
    {   /* 0041e217 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e219u; recomp_jump(c, 0x41e229u); return; }  /* 0041e219 JE 0x41e229 */
    c->eip = 0x41e219u; recomp_jump(c, 0x41e21bu); return;
}
__attribute__((noinline)) void fn_0041e21b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0xcu)));  /* 0041e21b MOVZX EAX,byte ptr [EAX + 0xc] */
    {   /* 0041e21f TEST dword ptr [ESP + 0x4],EAX */
        uint32_t r_ = (rd32((c->r[4] + 0x4u)) & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0041e223 SETNE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e226 RET 0x4 */
}
__attribute__((noinline)) void fn_0041e229(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041e229 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = 0x1u;  /* 0041e22d MOV EAX,0x1 */
    {   /* 0041e232 TEST EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0041e234 SETNE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e237 RET 0x4 */
}
__attribute__((noinline)) void fn_0041e240(X86 *RECOMP_CTX c) {
    {   /* 0041e240 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e242 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e247u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e242u; recomp_jump(c, 0x41e247u); return;
}
__attribute__((noinline)) void fn_0041e247(X86 *RECOMP_CTX c) {
    {   /* 0041e247 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e249u; recomp_jump(c, 0x41e24cu); return; }  /* 0041e249 JNE 0x41e24c */
    c->eip = 0x41e249u; recomp_jump(c, 0x41e24bu); return;
}
__attribute__((noinline)) void fn_0041e24b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e24b RET */
}
__attribute__((noinline)) void fn_0041e24c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0041e24c MOV EAX,dword ptr [EAX + 0x10] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e24f RET */
}
__attribute__((noinline)) void fn_0041e250(X86 *RECOMP_CTX c) {
    {   /* 0041e250 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e252 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e257u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e252u; recomp_jump(c, 0x41e257u); return;
}
__attribute__((noinline)) void fn_0041e257(X86 *RECOMP_CTX c) {
    {   /* 0041e257 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e259u; recomp_jump(c, 0x41e262u); return; }  /* 0041e259 JNE 0x41e262 */
    c->eip = 0x41e259u; recomp_jump(c, 0x41e25bu); return;
}
__attribute__((noinline)) void fn_0041e25b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0041e25b FLD float ptr [0xa60f94] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e261 RET */
}
__attribute__((noinline)) void fn_0041e262(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0041e262 FLD float ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e265 RET */
}
__attribute__((noinline)) void fn_0041e270(X86 *RECOMP_CTX c) {
    {   /* 0041e270 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e272 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e277u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e272u; recomp_jump(c, 0x41e277u); return;
}
__attribute__((noinline)) void fn_0041e277(X86 *RECOMP_CTX c) {
    {   /* 0041e277 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e279u; recomp_jump(c, 0x41e27cu); return; }  /* 0041e279 JNE 0x41e27c */
    c->eip = 0x41e279u; recomp_jump(c, 0x41e27bu); return;
}
__attribute__((noinline)) void fn_0041e27b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e27b RET */
}
__attribute__((noinline)) void fn_0041e27c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041e27c MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e27f RET */
}
__attribute__((noinline)) void fn_0041e280(X86 *RECOMP_CTX c) {
    {   /* 0041e280 PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e282 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e287u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e282u; recomp_jump(c, 0x41e287u); return;
}
__attribute__((noinline)) void fn_0041e287(X86 *RECOMP_CTX c) {
    {   /* 0041e287 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e289u; recomp_jump(c, 0x41e28cu); return; }  /* 0041e289 JNE 0x41e28c */
    c->eip = 0x41e289u; recomp_jump(c, 0x41e28bu); return;
}
__attribute__((noinline)) void fn_0041e28b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e28b RET */
}
__attribute__((noinline)) void fn_0041e28c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0xcu)));  /* 0041e28c MOVSX EAX,byte ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e290 RET */
}
__attribute__((noinline)) void fn_0041e2a0(X86 *RECOMP_CTX c) {
    {   /* 0041e2a0 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e2a2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e2a7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e2a2u; recomp_jump(c, 0x41e2a7u); return;
}
__attribute__((noinline)) void fn_0041e2a7(X86 *RECOMP_CTX c) {
    {   /* 0041e2a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e2a9u; recomp_jump(c, 0x41e2acu); return; }  /* 0041e2a9 JNE 0x41e2ac */
    c->eip = 0x41e2a9u; recomp_jump(c, 0x41e2abu); return;
}
__attribute__((noinline)) void fn_0041e2ab(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e2ab RET */
}
__attribute__((noinline)) void fn_0041e2ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041e2ac MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e2af RET */
}
__attribute__((noinline)) void fn_0041e2b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041e2b0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041e2b6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e2b8 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e2bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041e2be MOV dword ptr FS:[0x0],ESP */
    {   /* 0041e2c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e2c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041e2c7 MOV EDI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0041e2c9 MOV ECX,dword ptr [0xad7800] */
    {   /* 0041e2cf CALL 0x4529a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e2d4u);
        recomp_call(c, 0x4529a0u);
    }
    c->eip = 0x41e2cfu; recomp_jump(c, 0x41e2d4u); return;
}
__attribute__((noinline)) void fn_0041e2d4(X86 *RECOMP_CTX c) {
    {   /* 0041e2d4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0041e2d6 MOV ESI,dword ptr [ESP + 0x18] */
    if (!c->eflags_zf) { c->eip = 0x41e2dau; recomp_jump(c, 0x41e2ebu); return; }  /* 0041e2da JNE 0x41e2eb */
    c->eip = 0x41e2dau; recomp_jump(c, 0x41e2dcu); return;
}
__attribute__((noinline)) void fn_0041e2dc(X86 *RECOMP_CTX c) {
    {   /* 0041e2dc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e2deu; recomp_jump(c, 0x41e2ebu); return; }  /* 0041e2de JE 0x41e2eb */
    c->eip = 0x41e2deu; recomp_jump(c, 0x41e2e0u); return;
}
__attribute__((noinline)) void fn_0041e2e0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0041e2e0 MOV ECX,ESI */
    {   /* 0041e2e2 CALL 0x4d0fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e2e7u);
        recomp_call(c, 0x4d0fd0u);
    }
    c->eip = 0x41e2e2u; recomp_jump(c, 0x41e2e7u); return;
}
__attribute__((noinline)) void fn_0041e2e7(X86 *RECOMP_CTX c) {
    {   /* 0041e2e7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e2e9u; recomp_jump(c, 0x41e344u); return; }  /* 0041e2e9 JE 0x41e344 */
    c->eip = 0x41e2e9u; recomp_jump(c, 0x41e2ebu); return;
}
__attribute__((noinline)) void fn_0041e2eb(X86 *RECOMP_CTX c) {
    {   /* 0041e2eb PUSH 0x22 */
        uint32_t v_ = 0x22u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041e2ed MOV ECX,EDI */
    {   /* 0041e2ef CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e2f4u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e2efu; recomp_jump(c, 0x41e2f4u); return;
}
__attribute__((noinline)) void fn_0041e2f4(X86 *RECOMP_CTX c) {
    {   /* 0041e2f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e2f6u; recomp_jump(c, 0x41e341u); return; }  /* 0041e2f6 JNE 0x41e341 */
    c->eip = 0x41e2f6u; recomp_jump(c, 0x41e2f8u); return;
}
__attribute__((noinline)) void fn_0041e2f8(X86 *RECOMP_CTX c) {
    {   /* 0041e2f8 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e2fa CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e2ffu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41e2fau; recomp_jump(c, 0x41e2ffu); return;
}
__attribute__((noinline)) void fn_0041e2ff(X86 *RECOMP_CTX c) {
    {   /* 0041e2ff ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041e302 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041e306 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041e308 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41e310u; recomp_jump(c, 0x41e31cu); return; }  /* 0041e310 JE 0x41e31c */
    c->eip = 0x41e310u; recomp_jump(c, 0x41e312u); return;
}
__attribute__((noinline)) void fn_0041e312(X86 *RECOMP_CTX c) {
    {   /* 0041e312 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041e313 MOV ECX,EAX */
    {   /* 0041e315 CALL 0x428480 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e31au);
        recomp_call(c, 0x428480u);
    }
    c->eip = 0x41e315u; recomp_jump(c, 0x41e31au); return;
}
__attribute__((noinline)) void fn_0041e31a(X86 *RECOMP_CTX c) {
    c->eip = 0x41e31au; recomp_jump(c, 0x41e31eu); return;  /* 0041e31a JMP 0x41e31e */
}
__attribute__((noinline)) void fn_0041e31c(X86 *RECOMP_CTX c) {
    {   /* 0041e31c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41e31cu; recomp_jump(c, 0x41e31eu); return;
}
__attribute__((noinline)) void fn_0041e31e(X86 *RECOMP_CTX c) {
    {   /* 0041e31e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041e31f MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041e321 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041e329 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e32eu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41e329u; recomp_jump(c, 0x41e32eu); return;
}
__attribute__((noinline)) void fn_0041e32e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041e32e MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e332 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e339 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041e33a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041e33b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e33e RET 0x4 */
}
__attribute__((noinline)) void fn_0041e341(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[6]));  /* 0041e341 MOV dword ptr [EAX + 0xc],ESI */
    c->eip = 0x41e341u; recomp_jump(c, 0x41e344u); return;
}
__attribute__((noinline)) void fn_0041e344(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041e344 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041e348 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e349 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e350 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041e351 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e354 RET 0x4 */
}
__attribute__((noinline)) void fn_0041e360(X86 *RECOMP_CTX c) {
    {   /* 0041e360 PUSH 0x22 */
        uint32_t v_ = 0x22u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e362 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e367u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e362u; recomp_jump(c, 0x41e367u); return;
}
__attribute__((noinline)) void fn_0041e367(X86 *RECOMP_CTX c) {
    {   /* 0041e367 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e369u; recomp_jump(c, 0x41e36fu); return; }  /* 0041e369 JE 0x41e36f */
    c->eip = 0x41e369u; recomp_jump(c, 0x41e36bu); return;
}
__attribute__((noinline)) void fn_0041e36b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041e36b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e36e RET */
}
__attribute__((noinline)) void fn_0041e36f(X86 *RECOMP_CTX c) {
    {   /* 0041e36f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e371 RET */
}
__attribute__((noinline)) void fn_0041e380(X86 *RECOMP_CTX c) {
    {   /* 0041e380 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e382 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e387u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e382u; recomp_jump(c, 0x41e387u); return;
}
__attribute__((noinline)) void fn_0041e387(X86 *RECOMP_CTX c) {
    {   /* 0041e387 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e389u; recomp_jump(c, 0x41e38fu); return; }  /* 0041e389 JE 0x41e38f */
    c->eip = 0x41e389u; recomp_jump(c, 0x41e38bu); return;
}
__attribute__((noinline)) void fn_0041e38b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041e38b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e38e RET */
}
__attribute__((noinline)) void fn_0041e38f(X86 *RECOMP_CTX c) {
    {   /* 0041e38f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e391 RET */
}
__attribute__((noinline)) void fn_0041e3a0(X86 *RECOMP_CTX c) {
    {   /* 0041e3a0 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e3a2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e3a7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e3a2u; recomp_jump(c, 0x41e3a7u); return;
}
__attribute__((noinline)) void fn_0041e3a7(X86 *RECOMP_CTX c) {
    {   /* 0041e3a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e3a9u; recomp_jump(c, 0x41e3afu); return; }  /* 0041e3a9 JE 0x41e3af */
    c->eip = 0x41e3a9u; recomp_jump(c, 0x41e3abu); return;
}
__attribute__((noinline)) void fn_0041e3ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0041e3ab MOV EAX,dword ptr [EAX + 0x10] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e3ae RET */
}
__attribute__((noinline)) void fn_0041e3af(X86 *RECOMP_CTX c) {
    {   /* 0041e3af XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e3b1 RET */
}
__attribute__((noinline)) void fn_0041e3c0(X86 *RECOMP_CTX c) {
    {   /* 0041e3c0 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e3c2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e3c7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e3c2u; recomp_jump(c, 0x41e3c7u); return;
}
__attribute__((noinline)) void fn_0041e3c7(X86 *RECOMP_CTX c) {
    {   /* 0041e3c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e3c9u; recomp_jump(c, 0x41e3cfu); return; }  /* 0041e3c9 JE 0x41e3cf */
    c->eip = 0x41e3c9u; recomp_jump(c, 0x41e3cbu); return;
}
__attribute__((noinline)) void fn_0041e3cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0041e3cb MOV EAX,dword ptr [EAX + 0x14] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e3ce RET */
}
__attribute__((noinline)) void fn_0041e3cf(X86 *RECOMP_CTX c) {
    {   /* 0041e3cf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e3d1 RET */
}
__attribute__((noinline)) void fn_0041e3e0(X86 *RECOMP_CTX c) {
    {   /* 0041e3e0 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e3e2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e3e7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e3e2u; recomp_jump(c, 0x41e3e7u); return;
}
__attribute__((noinline)) void fn_0041e3e7(X86 *RECOMP_CTX c) {
    {   /* 0041e3e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e3e9u; recomp_jump(c, 0x41e3efu); return; }  /* 0041e3e9 JE 0x41e3ef */
    c->eip = 0x41e3e9u; recomp_jump(c, 0x41e3ebu); return;
}
__attribute__((noinline)) void fn_0041e3eb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x18u))) & 0xffu);  /* 0041e3eb MOV AL,byte ptr [EAX + 0x18] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e3ee RET */
}
__attribute__((noinline)) void fn_0041e3ef(X86 *RECOMP_CTX c) {
    {   /* 0041e3ef XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e3f1 RET */
}
__attribute__((noinline)) void fn_0041e400(X86 *RECOMP_CTX c) {
    {   /* 0041e400 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e402 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e407u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e402u; recomp_jump(c, 0x41e407u); return;
}
__attribute__((noinline)) void fn_0041e407(X86 *RECOMP_CTX c) {
    {   /* 0041e407 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e409u; recomp_jump(c, 0x41e40fu); return; }  /* 0041e409 JE 0x41e40f */
    c->eip = 0x41e409u; recomp_jump(c, 0x41e40bu); return;
}
__attribute__((noinline)) void fn_0041e40b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x19u))) & 0xffu);  /* 0041e40b MOV AL,byte ptr [EAX + 0x19] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e40e RET */
}
__attribute__((noinline)) void fn_0041e40f(X86 *RECOMP_CTX c) {
    {   /* 0041e40f XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e411 RET */
}
__attribute__((noinline)) void fn_0041e420(X86 *RECOMP_CTX c) {
    {   /* 0041e420 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e422 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041e427 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041e42d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041e42e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041e435 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e436 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e437 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e438 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041e43a MOV EDI,ECX */
    {   /* 0041e43c CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e441u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e43cu; recomp_jump(c, 0x41e441u); return;
}
__attribute__((noinline)) void fn_0041e441(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041e441 MOV ESI,EAX */
    {   /* 0041e443 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e445u; recomp_jump(c, 0x41e46fu); return; }  /* 0041e445 JE 0x41e46f */
    c->eip = 0x41e445u; recomp_jump(c, 0x41e447u); return;
}
__attribute__((noinline)) void fn_0041e447(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0041e447 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0041e44a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e44cu; recomp_jump(c, 0x41e455u); return; }  /* 0041e44c JE 0x41e455 */
    c->eip = 0x41e44cu; recomp_jump(c, 0x41e44eu); return;
}
__attribute__((noinline)) void fn_0041e44e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0041e44e MOV EAX,dword ptr [ECX] */
    {   /* 0041e450 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e452 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x41e455u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41e452u; recomp_jump(c, 0x41e455u); return;
}
__attribute__((noinline)) void fn_0041e455(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0041e455 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0041e459 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0041e45a MOV dword ptr [ESI + 0xc],ECX */
    {   /* 0041e45d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041e45e MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e462 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e469 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e46c RET 0x4 */
}
__attribute__((noinline)) void fn_0041e46f(X86 *RECOMP_CTX c) {
    {   /* 0041e46f PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e471 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e476u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41e471u; recomp_jump(c, 0x41e476u); return;
}
__attribute__((noinline)) void fn_0041e476(X86 *RECOMP_CTX c) {
    {   /* 0041e476 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041e479 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041e47d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0041e47f MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x41e487u; recomp_jump(c, 0x41e497u); return; }  /* 0041e487 JE 0x41e497 */
    c->eip = 0x41e487u; recomp_jump(c, 0x41e489u); return;
}
__attribute__((noinline)) void fn_0041e489(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0041e489 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0041e48d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041e48e MOV ECX,EAX */
    {   /* 0041e490 CALL 0x4284e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e495u);
        recomp_call(c, 0x4284e0u);
    }
    c->eip = 0x41e490u; recomp_jump(c, 0x41e495u); return;
}
__attribute__((noinline)) void fn_0041e495(X86 *RECOMP_CTX c) {
    c->eip = 0x41e495u; recomp_jump(c, 0x41e499u); return;  /* 0041e495 JMP 0x41e499 */
}
__attribute__((noinline)) void fn_0041e497(X86 *RECOMP_CTX c) {
    {   /* 0041e497 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41e497u; recomp_jump(c, 0x41e499u); return;
}
__attribute__((noinline)) void fn_0041e499(X86 *RECOMP_CTX c) {
    {   /* 0041e499 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041e49a MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041e49c MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0041e4a4 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e4a9u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41e4a4u; recomp_jump(c, 0x41e4a9u); return;
}
__attribute__((noinline)) void fn_0041e4a9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041e4a9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0041e4ad POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041e4ae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e4af MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e4b6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e4b9 RET 0x4 */
}
__attribute__((noinline)) void fn_0041e4c0(X86 *RECOMP_CTX c) {
    {   /* 0041e4c0 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e4c2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e4c7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e4c2u; recomp_jump(c, 0x41e4c7u); return;
}
__attribute__((noinline)) void fn_0041e4c7(X86 *RECOMP_CTX c) {
    {   /* 0041e4c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e4c9u; recomp_jump(c, 0x41e4cfu); return; }  /* 0041e4c9 JE 0x41e4cf */
    c->eip = 0x41e4c9u; recomp_jump(c, 0x41e4cbu); return;
}
__attribute__((noinline)) void fn_0041e4cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041e4cb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e4ce RET */
}
__attribute__((noinline)) void fn_0041e4cf(X86 *RECOMP_CTX c) {
    {   /* 0041e4cf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e4d1 RET */
}
__attribute__((noinline)) void fn_0041e4e0(X86 *RECOMP_CTX c) {
    {   /* 0041e4e0 PUSH 0x3d */
        uint32_t v_ = 0x3du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e4e2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e4e7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e4e2u; recomp_jump(c, 0x41e4e7u); return;
}
__attribute__((noinline)) void fn_0041e4e7(X86 *RECOMP_CTX c) {
    {   /* 0041e4e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e4e9u; recomp_jump(c, 0x41e4efu); return; }  /* 0041e4e9 JE 0x41e4ef */
    c->eip = 0x41e4e9u; recomp_jump(c, 0x41e4ebu); return;
}
__attribute__((noinline)) void fn_0041e4eb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0041e4eb FLD float ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e4ee RET */
}
__attribute__((noinline)) void fn_0041e4ef(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0041e4ef FLD float ptr [0xa60f94] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e4f5 RET */
}
__attribute__((noinline)) void fn_0041e500(X86 *RECOMP_CTX c) {
    {   /* 0041e500 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e501 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041e502 MOV ESI,ECX */
    {   /* 0041e504 PUSH 0x9f0cdc */
        uint32_t v_ = 0x9f0cdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 0041e509 MOV ECX,0xad5b00 */
    {   /* 0041e50e CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e513u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x41e50eu; recomp_jump(c, 0x41e513u); return;
}
__attribute__((noinline)) void fn_0041e513(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0041e513 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0041e516 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041e518 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e51au; recomp_jump(c, 0x41e558u); return; }  /* 0041e51a JE 0x41e558 */
    c->eip = 0x41e51au; recomp_jump(c, 0x41e51cu); return;
}
__attribute__((noinline)) void fn_0041e51c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0041e51c LEA ESP,dword ptr [ESP] */
    c->eip = 0x41e51cu; recomp_jump(c, 0x41e520u); return;
}
__attribute__((noinline)) void fn_0041e520(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 0041e520 MOVZX ECX,byte ptr [EAX + 0x4] */
    {   /* 0041e524 ADD ECX,-0x12 */
        uint32_t a_ = c->r[1], b_ = 0xffffffeeu;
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
    {   /* 0041e527 CMP ECX,0x43 */
        uint32_t a_ = c->r[1], b_ = 0x43u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x41e52au; recomp_jump(c, 0x41e552u); return; }  /* 0041e52a JA 0x41e552 */
    c->eip = 0x41e52au; recomp_jump(c, 0x41e52cu); return;
}
__attribute__((noinline)) void fn_0041e52c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x41e574u)));  /* 0041e52c MOVZX ECX,byte ptr [ECX + 0x41e574] */
    {   /* 0041e533 JMP dword ptr [ECX*0x4 + 0x41e568] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x41e568u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0041e53a(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041e53a MOV BL,0x1 */
    c->eip = 0x41e53au; recomp_jump(c, 0x41e53cu); return;
}
__attribute__((noinline)) void fn_0041e53c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0041e53c MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0041e53f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e541u; recomp_jump(c, 0x41e520u); return; }  /* 0041e541 JNE 0x41e520 */
    c->eip = 0x41e541u; recomp_jump(c, 0x41e543u); return;
}
__attribute__((noinline)) void fn_0041e543(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 0041e543 MOV ECX,0xad5b00 */
    {   /* 0041e548 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e54du);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x41e548u; recomp_jump(c, 0x41e54du); return;
}
__attribute__((noinline)) void fn_0041e54d(X86 *RECOMP_CTX c) {
    {   /* 0041e54d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0041e54e MOV AL,BL */
    {   /* 0041e550 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e551 RET */
}
__attribute__((noinline)) void fn_0041e552(X86 *RECOMP_CTX c) {
    {   /* 0041e552 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e554u; recomp_jump(c, 0x41e558u); return; }  /* 0041e554 JE 0x41e558 */
    c->eip = 0x41e554u; recomp_jump(c, 0x41e556u); return;
}
__attribute__((noinline)) void fn_0041e556(X86 *RECOMP_CTX c) {
    {   /* 0041e556 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41e556u; recomp_jump(c, 0x41e558u); return;
}
__attribute__((noinline)) void fn_0041e558(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 0041e558 MOV ECX,0xad5b00 */
    {   /* 0041e55d CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e562u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x41e55du; recomp_jump(c, 0x41e562u); return;
}
__attribute__((noinline)) void fn_0041e562(X86 *RECOMP_CTX c) {
    {   /* 0041e562 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0041e563 MOV AL,BL */
    {   /* 0041e565 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e566 RET */
}
__attribute__((noinline)) void fn_0041e5c0(X86 *RECOMP_CTX c) {
    {   /* 0041e5c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041e5c1 MOV ESI,ECX */
    {   /* 0041e5c3 PUSH 0x9f0cdc */
        uint32_t v_ = 0x9f0cdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 0041e5c8 MOV ECX,0xad5b00 */
    {   /* 0041e5cd CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e5d2u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x41e5cdu; recomp_jump(c, 0x41e5d2u); return;
}
__attribute__((noinline)) void fn_0041e5d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0041e5d2 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0041e5d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041e5d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x41e5d8u; recomp_jump(c, 0x41e61fu); return; }  /* 0041e5d8 JE 0x41e61f */
    c->eip = 0x41e5d8u; recomp_jump(c, 0x41e5dau); return;
}
__attribute__((noinline)) void fn_0041e5da(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0041e5da MOV DL,byte ptr [ESP + 0x4] */
    c->r[7] = c->r[7];  /* 0041e5de MOV EDI,EDI */
    c->eip = 0x41e5deu; recomp_jump(c, 0x41e5e0u); return;
}
__attribute__((noinline)) void fn_0041e5e0(X86 *RECOMP_CTX c) {
    {   /* 0041e5e0 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e5e2u; recomp_jump(c, 0x41e5feu); return; }  /* 0041e5e2 JE 0x41e5fe */
    c->eip = 0x41e5e2u; recomp_jump(c, 0x41e5e4u); return;
}
__attribute__((noinline)) void fn_0041e5e4(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 0041e5e4 MOVZX ECX,byte ptr [EAX + 0x4] */
    {   /* 0041e5e8 ADD ECX,-0x12 */
        uint32_t a_ = c->r[1], b_ = 0xffffffeeu;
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
    {   /* 0041e5eb CMP ECX,0x43 */
        uint32_t a_ = c->r[1], b_ = 0x43u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x41e5eeu; recomp_jump(c, 0x41e62eu); return; }  /* 0041e5ee JA 0x41e62e */
    c->eip = 0x41e5eeu; recomp_jump(c, 0x41e5f0u); return;
}
__attribute__((noinline)) void fn_0041e5f0(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x41e648u)));  /* 0041e5f0 MOVZX ECX,byte ptr [ECX + 0x41e648] */
    {   /* 0041e5f7 JMP dword ptr [ECX*0x4 + 0x41e640] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x41e640u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0041e5fe(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 0041e5fe MOVZX ECX,byte ptr [EAX + 0x4] */
    {   /* 0041e602 ADD ECX,-0x12 */
        uint32_t a_ = c->r[1], b_ = 0xffffffeeu;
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
    {   /* 0041e605 CMP ECX,0x43 */
        uint32_t a_ = c->r[1], b_ = 0x43u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x41e608u; recomp_jump(c, 0x41e62eu); return; }  /* 0041e608 JA 0x41e62e */
    c->eip = 0x41e608u; recomp_jump(c, 0x41e60au); return;
}
__attribute__((noinline)) void fn_0041e60a(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x41e694u)));  /* 0041e60a MOVZX ECX,byte ptr [ECX + 0x41e694] */
    {   /* 0041e611 JMP dword ptr [ECX*0x4 + 0x41e68c] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x41e68cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0041e618(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0041e618 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0041e61b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e61du; recomp_jump(c, 0x41e5e0u); return; }  /* 0041e61d JNE 0x41e5e0 */
    c->eip = 0x41e61du; recomp_jump(c, 0x41e61fu); return;
}
__attribute__((noinline)) void fn_0041e61f(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 0041e61f MOV ECX,0xad5b00 */
    {   /* 0041e624 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e629u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x41e624u; recomp_jump(c, 0x41e629u); return;
}
__attribute__((noinline)) void fn_0041e629(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041e629 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e62b RET 0x4 */
}
__attribute__((noinline)) void fn_0041e62e(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 0041e62e MOV ECX,0xad5b00 */
    {   /* 0041e633 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e638u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x41e633u; recomp_jump(c, 0x41e638u); return;
}
__attribute__((noinline)) void fn_0041e638(X86 *RECOMP_CTX c) {
    {   /* 0041e638 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e63a RET 0x4 */
}
__attribute__((noinline)) void fn_0041e6e0(X86 *RECOMP_CTX c) {
    {   /* 0041e6e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e6e2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041e6e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041e6ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041e6ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0041e6f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e6f6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e6f7 PUSH 0x36 */
        uint32_t v_ = 0x36u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041e6f9 MOV EDI,ECX */
    {   /* 0041e6fb CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e700u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e6fbu; recomp_jump(c, 0x41e700u); return;
}
__attribute__((noinline)) void fn_0041e700(X86 *RECOMP_CTX c) {
    {   /* 0041e700 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e702u; recomp_jump(c, 0x41e758u); return; }  /* 0041e702 JNE 0x41e758 */
    c->eip = 0x41e702u; recomp_jump(c, 0x41e704u); return;
}
__attribute__((noinline)) void fn_0041e704(X86 *RECOMP_CTX c) {
    {   /* 0041e704 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e705 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e707 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e70cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41e707u; recomp_jump(c, 0x41e70cu); return;
}
__attribute__((noinline)) void fn_0041e70c(X86 *RECOMP_CTX c) {
    {   /* 0041e70c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041e70f MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041e713 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0041e715 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x41e71du; recomp_jump(c, 0x41e72fu); return; }  /* 0041e71d JE 0x41e72f */
    c->eip = 0x41e71du; recomp_jump(c, 0x41e71fu); return;
}
__attribute__((noinline)) void fn_0041e71f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0041e71f MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0041e723 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041e724 MOV ECX,EAX */
    {   /* 0041e726 CALL 0x4285a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e72bu);
        recomp_call(c, 0x4285a0u);
    }
    c->eip = 0x41e726u; recomp_jump(c, 0x41e72bu); return;
}
__attribute__((noinline)) void fn_0041e72b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041e72b MOV ESI,EAX */
    c->eip = 0x41e72du; recomp_jump(c, 0x41e731u); return;  /* 0041e72d JMP 0x41e731 */
}
__attribute__((noinline)) void fn_0041e72f(X86 *RECOMP_CTX c) {
    {   /* 0041e72f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41e72fu; recomp_jump(c, 0x41e731u); return;
}
__attribute__((noinline)) void fn_0041e731(X86 *RECOMP_CTX c) {
    {   /* 0041e731 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041e732 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041e734 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0041e73c CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e741u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41e73cu; recomp_jump(c, 0x41e741u); return;
}
__attribute__((noinline)) void fn_0041e741(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x10u), (uint8_t)(0x0u));  /* 0041e741 MOV byte ptr [ESI + 0x10],0x0 */
    {   /* 0041e745 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041e746 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041e747 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e74b MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e752 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e755 RET 0x4 */
}
__attribute__((noinline)) void fn_0041e758(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041e758 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041e75c MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0041e760 MOV dword ptr [EAX + 0xc],EDX */
    wr8((c->r[0] + 0x10u), (uint8_t)(0x0u));  /* 0041e763 MOV byte ptr [EAX + 0x10],0x0 */
    {   /* 0041e767 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e768 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e76f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e772 RET 0x4 */
}
__attribute__((noinline)) void fn_0041e780(X86 *RECOMP_CTX c) {
    {   /* 0041e780 PUSH 0x36 */
        uint32_t v_ = 0x36u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e782 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e787u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e782u; recomp_jump(c, 0x41e787u); return;
}
__attribute__((noinline)) void fn_0041e787(X86 *RECOMP_CTX c) {
    {   /* 0041e787 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e789u; recomp_jump(c, 0x41e792u); return; }  /* 0041e789 JE 0x41e792 */
    c->eip = 0x41e789u; recomp_jump(c, 0x41e78bu); return;
}
__attribute__((noinline)) void fn_0041e78b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0041e78b MOV CL,byte ptr [ESP + 0x4] */
    wr8((c->r[0] + 0x10u), (uint8_t)((uint8_t)c->r[1]));  /* 0041e78f MOV byte ptr [EAX + 0x10],CL */
    c->eip = 0x41e78fu; recomp_jump(c, 0x41e792u); return;
}
__attribute__((noinline)) void fn_0041e792(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e792 RET 0x4 */
}
__attribute__((noinline)) void fn_0041e7a0(X86 *RECOMP_CTX c) {
    {   /* 0041e7a0 PUSH 0x36 */
        uint32_t v_ = 0x36u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e7a2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e7a7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e7a2u; recomp_jump(c, 0x41e7a7u); return;
}
__attribute__((noinline)) void fn_0041e7a7(X86 *RECOMP_CTX c) {
    {   /* 0041e7a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e7a9u; recomp_jump(c, 0x41e7afu); return; }  /* 0041e7a9 JE 0x41e7af */
    c->eip = 0x41e7a9u; recomp_jump(c, 0x41e7abu); return;
}
__attribute__((noinline)) void fn_0041e7ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041e7ab MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e7ae RET */
}
__attribute__((noinline)) void fn_0041e7af(X86 *RECOMP_CTX c) {
    {   /* 0041e7af OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e7b2 RET */
}
__attribute__((noinline)) void fn_0041e7c0(X86 *RECOMP_CTX c) {
    {   /* 0041e7c0 PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e7c2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e7c7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e7c2u; recomp_jump(c, 0x41e7c7u); return;
}
__attribute__((noinline)) void fn_0041e7c7(X86 *RECOMP_CTX c) {
    {   /* 0041e7c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e7c9u; recomp_jump(c, 0x41e7cfu); return; }  /* 0041e7c9 JE 0x41e7cf */
    c->eip = 0x41e7c9u; recomp_jump(c, 0x41e7cbu); return;
}
__attribute__((noinline)) void fn_0041e7cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041e7cb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e7ce RET */
}
__attribute__((noinline)) void fn_0041e7cf(X86 *RECOMP_CTX c) {
    {   /* 0041e7cf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e7d1 RET */
}
__attribute__((noinline)) void fn_0041e7e0(X86 *RECOMP_CTX c) {
    {   /* 0041e7e0 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e7e2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e7e7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e7e2u; recomp_jump(c, 0x41e7e7u); return;
}
__attribute__((noinline)) void fn_0041e7e7(X86 *RECOMP_CTX c) {
    {   /* 0041e7e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e7e9u; recomp_jump(c, 0x41e7efu); return; }  /* 0041e7e9 JE 0x41e7ef */
    c->eip = 0x41e7e9u; recomp_jump(c, 0x41e7ebu); return;
}
__attribute__((noinline)) void fn_0041e7eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041e7eb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e7ee RET */
}
__attribute__((noinline)) void fn_0041e7ef(X86 *RECOMP_CTX c) {
    {   /* 0041e7ef XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e7f1 RET */
}
__attribute__((noinline)) void fn_0041e800(X86 *RECOMP_CTX c) {
    {   /* 0041e800 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e802 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041e807 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041e80d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041e80e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041e815 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e816 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e817 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e818 PUSH 0x21 */
        uint32_t v_ = 0x21u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041e81a MOV EDI,ECX */
    {   /* 0041e81c CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e821u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e81cu; recomp_jump(c, 0x41e821u); return;
}
__attribute__((noinline)) void fn_0041e821(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041e821 MOV ESI,EAX */
    {   /* 0041e823 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e825u; recomp_jump(c, 0x41e85au); return; }  /* 0041e825 JNE 0x41e85a */
    c->eip = 0x41e825u; recomp_jump(c, 0x41e827u); return;
}
__attribute__((noinline)) void fn_0041e827(X86 *RECOMP_CTX c) {
    {   /* 0041e827 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e829 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e82eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41e829u; recomp_jump(c, 0x41e82eu); return;
}
__attribute__((noinline)) void fn_0041e82e(X86 *RECOMP_CTX c) {
    {   /* 0041e82e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041e831 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041e835 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0041e837 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x41e83bu; recomp_jump(c, 0x41e846u); return; }  /* 0041e83b JE 0x41e846 */
    c->eip = 0x41e83bu; recomp_jump(c, 0x41e83du); return;
}
__attribute__((noinline)) void fn_0041e83d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041e83d MOV ECX,EAX */
    {   /* 0041e83f CALL 0x4286f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e844u);
        recomp_call(c, 0x4286f0u);
    }
    c->eip = 0x41e83fu; recomp_jump(c, 0x41e844u); return;
}
__attribute__((noinline)) void fn_0041e844(X86 *RECOMP_CTX c) {
    c->eip = 0x41e844u; recomp_jump(c, 0x41e848u); return;  /* 0041e844 JMP 0x41e848 */
}
__attribute__((noinline)) void fn_0041e846(X86 *RECOMP_CTX c) {
    {   /* 0041e846 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41e846u; recomp_jump(c, 0x41e848u); return;
}
__attribute__((noinline)) void fn_0041e848(X86 *RECOMP_CTX c) {
    {   /* 0041e848 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041e849 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041e84b MOV dword ptr [ESP + 0x18],0xffffffff */
    c->r[6] = c->r[0];  /* 0041e853 MOV ESI,EAX */
    {   /* 0041e855 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e85au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41e855u; recomp_jump(c, 0x41e85au); return;
}
__attribute__((noinline)) void fn_0041e85a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0041e85a MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0041e85e MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0041e862 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e863 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041e864 MOV ECX,ESI */
    {   /* 0041e866 CALL 0x4293f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e86bu);
        recomp_call(c, 0x4293f0u);
    }
    c->eip = 0x41e866u; recomp_jump(c, 0x41e86bu); return;
}
__attribute__((noinline)) void fn_0041e86b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041e86b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0041e86f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041e870 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e871 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e878 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0041e87b RET 0x8 */
}
__attribute__((noinline)) void fn_0041e880(X86 *RECOMP_CTX c) {
    {   /* 0041e880 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e882 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041e887 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041e88d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041e88e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041e895 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e896 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e897 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e898 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041e89a MOV EDI,ECX */
    {   /* 0041e89c CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e8a1u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e89cu; recomp_jump(c, 0x41e8a1u); return;
}
__attribute__((noinline)) void fn_0041e8a1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041e8a1 MOV ESI,EAX */
    {   /* 0041e8a3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41e8a5u; recomp_jump(c, 0x41e8dau); return; }  /* 0041e8a5 JNE 0x41e8da */
    c->eip = 0x41e8a5u; recomp_jump(c, 0x41e8a7u); return;
}
__attribute__((noinline)) void fn_0041e8a7(X86 *RECOMP_CTX c) {
    {   /* 0041e8a7 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e8a9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e8aeu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41e8a9u; recomp_jump(c, 0x41e8aeu); return;
}
__attribute__((noinline)) void fn_0041e8ae(X86 *RECOMP_CTX c) {
    {   /* 0041e8ae ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041e8b1 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041e8b5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0041e8b7 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x41e8bbu; recomp_jump(c, 0x41e8c6u); return; }  /* 0041e8bb JE 0x41e8c6 */
    c->eip = 0x41e8bbu; recomp_jump(c, 0x41e8bdu); return;
}
__attribute__((noinline)) void fn_0041e8bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041e8bd MOV ECX,EAX */
    {   /* 0041e8bf CALL 0x428710 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e8c4u);
        recomp_call(c, 0x428710u);
    }
    c->eip = 0x41e8bfu; recomp_jump(c, 0x41e8c4u); return;
}
__attribute__((noinline)) void fn_0041e8c4(X86 *RECOMP_CTX c) {
    c->eip = 0x41e8c4u; recomp_jump(c, 0x41e8c8u); return;  /* 0041e8c4 JMP 0x41e8c8 */
}
__attribute__((noinline)) void fn_0041e8c6(X86 *RECOMP_CTX c) {
    {   /* 0041e8c6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41e8c6u; recomp_jump(c, 0x41e8c8u); return;
}
__attribute__((noinline)) void fn_0041e8c8(X86 *RECOMP_CTX c) {
    {   /* 0041e8c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041e8c9 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041e8cb MOV dword ptr [ESP + 0x18],0xffffffff */
    c->r[6] = c->r[0];  /* 0041e8d3 MOV ESI,EAX */
    {   /* 0041e8d5 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e8dau);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41e8d5u; recomp_jump(c, 0x41e8dau); return;
}
__attribute__((noinline)) void fn_0041e8da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0041e8da MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32(c->r[0]);  /* 0041e8de MOV ECX,dword ptr [EAX] */
    {   /* 0041e8e0 ADD ESI,0xc */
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
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0041e8e3 MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0041e8e5 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041e8e8 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0041e8ec MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0041e8ef MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0041e8f2 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0041e8f5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041e8f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e8f7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e8fe ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041e901 RET 0x4 */
}
__attribute__((noinline)) void fn_0041e910(X86 *RECOMP_CTX c) {
    {   /* 0041e910 PUSH 0x3e */
        uint32_t v_ = 0x3eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e912 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e917u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e912u; recomp_jump(c, 0x41e917u); return;
}
__attribute__((noinline)) void fn_0041e917(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041e917 RET */
}
__attribute__((noinline)) void fn_0041e920(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041e920 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041e926 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e928 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e92d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041e92e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041e935 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e936 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e937 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e938 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0041e939 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0041e93d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[1];  /* 0041e93f MOV EBP,ECX */
    if (c->eflags_zf) { c->eip = 0x41e941u; recomp_jump(c, 0x41e9e1u); return; }  /* 0041e941 JE 0x41e9e1 */
    c->eip = 0x41e941u; recomp_jump(c, 0x41e947u); return;
}
__attribute__((noinline)) void fn_0041e947(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 0041e947 MOV EBX,dword ptr [ESP + 0x24] */
    {   /* 0041e94b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e94du; recomp_jump(c, 0x41e9e1u); return; }  /* 0041e94d JE 0x41e9e1 */
    c->eip = 0x41e94du; recomp_jump(c, 0x41e953u); return;
}
__attribute__((noinline)) void fn_0041e953(X86 *RECOMP_CTX c) {
    {   /* 0041e953 PUSH 0x3e */
        uint32_t v_ = 0x3eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e955 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e95au);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41e955u; recomp_jump(c, 0x41e95au); return;
}
__attribute__((noinline)) void fn_0041e95a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041e95a MOV ESI,EAX */
    {   /* 0041e95c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41e95eu; recomp_jump(c, 0x41e995u); return; }  /* 0041e95e JE 0x41e995 */
    c->eip = 0x41e95eu; recomp_jump(c, 0x41e960u); return;
}
__attribute__((noinline)) void fn_0041e960(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0041e960 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0041e962 MOV ECX,EDI */
    {   /* 0041e964 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x41e96au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41e964u; recomp_jump(c, 0x41e96au); return;
}
__attribute__((noinline)) void fn_0041e96a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0041e96a MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[6] + 0xcu);  /* 0041e96c LEA ECX,dword ptr [ESI + 0xc] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0041e96f MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0041e971 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0041e974 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0041e977 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0041e97a MOV dword ptr [ECX + 0x8],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[3]));  /* 0041e97d MOV dword ptr [ESI + 0x18],EBX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0041e980 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e984 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e98b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041e98c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041e98d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0041e98e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0041e98f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0041e992 RET 0x8 */
}
__attribute__((noinline)) void fn_0041e995(X86 *RECOMP_CTX c) {
    {   /* 0041e995 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e997 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e99cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41e997u; recomp_jump(c, 0x41e99cu); return;
}
__attribute__((noinline)) void fn_0041e99c(X86 *RECOMP_CTX c) {
    {   /* 0041e99c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0041e99f MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0041e9a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0041e9a5 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x41e9adu; recomp_jump(c, 0x41e9bau); return; }  /* 0041e9ad JE 0x41e9ba */
    c->eip = 0x41e9adu; recomp_jump(c, 0x41e9afu); return;
}
__attribute__((noinline)) void fn_0041e9af(X86 *RECOMP_CTX c) {
    {   /* 0041e9af PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041e9b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041e9b1 MOV ECX,EAX */
    {   /* 0041e9b3 CALL 0x4287a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e9b8u);
        recomp_call(c, 0x4287a0u);
    }
    c->eip = 0x41e9b3u; recomp_jump(c, 0x41e9b8u); return;
}
__attribute__((noinline)) void fn_0041e9b8(X86 *RECOMP_CTX c) {
    c->eip = 0x41e9b8u; recomp_jump(c, 0x41e9bcu); return;  /* 0041e9b8 JMP 0x41e9bc */
}
__attribute__((noinline)) void fn_0041e9ba(X86 *RECOMP_CTX c) {
    {   /* 0041e9ba XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41e9bau; recomp_jump(c, 0x41e9bcu); return;
}
__attribute__((noinline)) void fn_0041e9bc(X86 *RECOMP_CTX c) {
    {   /* 0041e9bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0041e9bd MOV ECX,EBP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0041e9bf MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0041e9c7 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e9ccu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41e9c7u; recomp_jump(c, 0x41e9ccu); return;
}
__attribute__((noinline)) void fn_0041e9cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0041e9cc MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e9d0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e9d7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041e9d8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041e9d9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0041e9da POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0041e9db ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0041e9de RET 0x8 */
}
__attribute__((noinline)) void fn_0041e9e1(X86 *RECOMP_CTX c) {
    {   /* 0041e9e1 PUSH 0x3e */
        uint32_t v_ = 0x3eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0041e9e3 MOV ECX,EBP */
    {   /* 0041e9e5 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41e9eau);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41e9e5u; recomp_jump(c, 0x41e9eau); return;
}
__attribute__((noinline)) void fn_0041e9ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0041e9ea MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0041e9ee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041e9ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041e9f0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041e9f1 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041e9f8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0041e9f9 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0041e9fc RET 0x8 */
}
__attribute__((noinline)) void fn_0041ea00(X86 *RECOMP_CTX c) {
    {   /* 0041ea00 PUSH 0x3f */
        uint32_t v_ = 0x3fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ea02 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ea07u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ea02u; recomp_jump(c, 0x41ea07u); return;
}
__attribute__((noinline)) void fn_0041ea07(X86 *RECOMP_CTX c) {
    {   /* 0041ea07 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ea09u; recomp_jump(c, 0x41ea0fu); return; }  /* 0041ea09 JE 0x41ea0f */
    c->eip = 0x41ea09u; recomp_jump(c, 0x41ea0bu); return;
}
__attribute__((noinline)) void fn_0041ea0b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041ea0b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ea0e RET */
}
__attribute__((noinline)) void fn_0041ea0f(X86 *RECOMP_CTX c) {
    {   /* 0041ea0f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ea11 RET */
}
__attribute__((noinline)) void fn_0041ea20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041ea20 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041ea26 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ea28 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ea2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041ea2e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041ea35 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ea36 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0041ea37 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0041ea3b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0041ea3d MOV ESI,ECX */
    {   /* 0041ea3f PUSH 0x3f */
        uint32_t v_ = 0x3fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x41ea41u; recomp_jump(c, 0x41eaadu); return; }  /* 0041ea41 JE 0x41eaad */
    c->eip = 0x41ea41u; recomp_jump(c, 0x41ea43u); return;
}
__attribute__((noinline)) void fn_0041ea43(X86 *RECOMP_CTX c) {
    {   /* 0041ea43 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ea48u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ea43u; recomp_jump(c, 0x41ea48u); return;
}
__attribute__((noinline)) void fn_0041ea48(X86 *RECOMP_CTX c) {
    {   /* 0041ea48 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ea4au; recomp_jump(c, 0x41ea62u); return; }  /* 0041ea4a JE 0x41ea62 */
    c->eip = 0x41ea4au; recomp_jump(c, 0x41ea4cu); return;
}
__attribute__((noinline)) void fn_0041ea4c(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041ea4c MOV dword ptr [EAX + 0xc],EDI */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ea4f MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ea53 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ea5a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041ea5b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041ea5c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ea5f RET 0x4 */
}
__attribute__((noinline)) void fn_0041ea62(X86 *RECOMP_CTX c) {
    {   /* 0041ea62 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ea64 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ea69u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41ea64u; recomp_jump(c, 0x41ea69u); return;
}
__attribute__((noinline)) void fn_0041ea69(X86 *RECOMP_CTX c) {
    {   /* 0041ea69 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041ea6c MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041ea70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041ea72 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41ea7au; recomp_jump(c, 0x41ea85u); return; }  /* 0041ea7a JE 0x41ea85 */
    c->eip = 0x41ea7au; recomp_jump(c, 0x41ea7cu); return;
}
__attribute__((noinline)) void fn_0041ea7c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041ea7c MOV ECX,EAX */
    {   /* 0041ea7e CALL 0x428850 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ea83u);
        recomp_call(c, 0x428850u);
    }
    c->eip = 0x41ea7eu; recomp_jump(c, 0x41ea83u); return;
}
__attribute__((noinline)) void fn_0041ea83(X86 *RECOMP_CTX c) {
    c->eip = 0x41ea83u; recomp_jump(c, 0x41ea87u); return;  /* 0041ea83 JMP 0x41ea87 */
}
__attribute__((noinline)) void fn_0041ea85(X86 *RECOMP_CTX c) {
    {   /* 0041ea85 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41ea85u; recomp_jump(c, 0x41ea87u); return;
}
__attribute__((noinline)) void fn_0041ea87(X86 *RECOMP_CTX c) {
    {   /* 0041ea87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041ea88 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041ea8a MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041ea92 MOV dword ptr [EAX + 0xc],EDI */
    {   /* 0041ea95 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ea9au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41ea95u; recomp_jump(c, 0x41ea9au); return;
}
__attribute__((noinline)) void fn_0041ea9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ea9a MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ea9e MOV dword ptr FS:[0x0],ECX */
    {   /* 0041eaa5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041eaa6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041eaa7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041eaaa RET 0x4 */
}
__attribute__((noinline)) void fn_0041eaad(X86 *RECOMP_CTX c) {
    {   /* 0041eaad CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41eab2u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41eaadu; recomp_jump(c, 0x41eab2u); return;
}
__attribute__((noinline)) void fn_0041eab2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041eab2 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041eab6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041eab7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041eabe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041eabf ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041eac2 RET 0x4 */
}
__attribute__((noinline)) void fn_0041ead0(X86 *RECOMP_CTX c) {
    {   /* 0041ead0 PUSH 0x3f */
        uint32_t v_ = 0x3fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ead2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ead7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ead2u; recomp_jump(c, 0x41ead7u); return;
}
__attribute__((noinline)) void fn_0041ead7(X86 *RECOMP_CTX c) {
    {   /* 0041ead7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ead9u; recomp_jump(c, 0x41eae1u); return; }  /* 0041ead9 JE 0x41eae1 */
    c->eip = 0x41ead9u; recomp_jump(c, 0x41eadbu); return;
}
__attribute__((noinline)) void fn_0041eadb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x10u))) & 0xffu);  /* 0041eadb MOV AL,byte ptr [EAX + 0x10] */
    {   /* 0041eade AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041eae0 RET */
}
__attribute__((noinline)) void fn_0041eae1(X86 *RECOMP_CTX c) {
    {   /* 0041eae1 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041eae3 RET */
}
__attribute__((noinline)) void fn_0041eaf0(X86 *RECOMP_CTX c) {
    {   /* 0041eaf0 PUSH 0x3f */
        uint32_t v_ = 0x3fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eaf2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41eaf7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41eaf2u; recomp_jump(c, 0x41eaf7u); return;
}
__attribute__((noinline)) void fn_0041eaf7(X86 *RECOMP_CTX c) {
    {   /* 0041eaf7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41eaf9u; recomp_jump(c, 0x41eb15u); return; }  /* 0041eaf9 JE 0x41eb15 */
    c->eip = 0x41eaf9u; recomp_jump(c, 0x41eafbu); return;
}
__attribute__((noinline)) void fn_0041eafb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0041eafb MOV CL,byte ptr [ESP + 0x4] */
    {   /* 0041eaff TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x10u))) & 0xffu);  /* 0041eb01 MOV CL,byte ptr [EAX + 0x10] */
    if (c->eflags_zf) { c->eip = 0x41eb04u; recomp_jump(c, 0x41eb0fu); return; }  /* 0041eb04 JE 0x41eb0f */
    c->eip = 0x41eb04u; recomp_jump(c, 0x41eb06u); return;
}
__attribute__((noinline)) void fn_0041eb06(X86 *RECOMP_CTX c) {
    {   /* 0041eb06 OR CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] | 0x1u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[0] + 0x10u), (uint8_t)((uint8_t)c->r[1]));  /* 0041eb09 MOV byte ptr [EAX + 0x10],CL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041eb0c RET 0x4 */
}
__attribute__((noinline)) void fn_0041eb0f(X86 *RECOMP_CTX c) {
    {   /* 0041eb0f AND CL,0xfe */
        uint32_t r_ = ((uint8_t)c->r[1] & 0xfeu) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[0] + 0x10u), (uint8_t)((uint8_t)c->r[1]));  /* 0041eb12 MOV byte ptr [EAX + 0x10],CL */
    c->eip = 0x41eb12u; recomp_jump(c, 0x41eb15u); return;
}
__attribute__((noinline)) void fn_0041eb15(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041eb15 RET 0x4 */
}
__attribute__((noinline)) void fn_0041eb20(X86 *RECOMP_CTX c) {
    {   /* 0041eb20 PUSH 0x3f */
        uint32_t v_ = 0x3fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eb22 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41eb27u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41eb22u; recomp_jump(c, 0x41eb27u); return;
}
__attribute__((noinline)) void fn_0041eb27(X86 *RECOMP_CTX c) {
    {   /* 0041eb27 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41eb29u; recomp_jump(c, 0x41eb32u); return; }  /* 0041eb29 JE 0x41eb32 */
    c->eip = 0x41eb29u; recomp_jump(c, 0x41eb2bu); return;
}
__attribute__((noinline)) void fn_0041eb2b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0041eb2b MOV CL,byte ptr [ESP + 0x4] */
    wr8((c->r[0] + 0x10u), (uint8_t)((uint8_t)c->r[1]));  /* 0041eb2f MOV byte ptr [EAX + 0x10],CL */
    c->eip = 0x41eb2fu; recomp_jump(c, 0x41eb32u); return;
}
__attribute__((noinline)) void fn_0041eb32(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041eb32 RET 0x4 */
}
__attribute__((noinline)) void fn_0041eb40(X86 *RECOMP_CTX c) {
    {   /* 0041eb40 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eb42 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41eb47u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41eb42u; recomp_jump(c, 0x41eb47u); return;
}
__attribute__((noinline)) void fn_0041eb47(X86 *RECOMP_CTX c) {
    {   /* 0041eb47 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41eb49u; recomp_jump(c, 0x41eb4fu); return; }  /* 0041eb49 JE 0x41eb4f */
    c->eip = 0x41eb49u; recomp_jump(c, 0x41eb4bu); return;
}
__attribute__((noinline)) void fn_0041eb4b(X86 *RECOMP_CTX c) {
    {   /* 0041eb4b ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041eb4e RET */
}
__attribute__((noinline)) void fn_0041eb4f(X86 *RECOMP_CTX c) {
    {   /* 0041eb4f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041eb51 RET */
}
__attribute__((noinline)) void fn_0041eb60(X86 *RECOMP_CTX c) {
    {   /* 0041eb60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eb61 PUSH 0x41 */
        uint32_t v_ = 0x41u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eb63 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041eb65 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41eb6au);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41eb65u; recomp_jump(c, 0x41eb6au); return;
}
__attribute__((noinline)) void fn_0041eb6a(X86 *RECOMP_CTX c) {
    {   /* 0041eb6a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41eb6cu; recomp_jump(c, 0x41eb73u); return; }  /* 0041eb6c JE 0x41eb73 */
    c->eip = 0x41eb6cu; recomp_jump(c, 0x41eb6eu); return;
}
__attribute__((noinline)) void fn_0041eb6e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041eb6e MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0041eb71 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041eb72 RET */
}
__attribute__((noinline)) void fn_0041eb73(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0041eb73 MOV EAX,ESI */
    {   /* 0041eb75 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041eb76 RET */
}
__attribute__((noinline)) void fn_0041eb80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041eb80 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041eb86 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eb88 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eb8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041eb8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041eb95 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0041eb96 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0041eb9a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041eb9c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eb9d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041eb9e MOV EDI,ECX */
    {   /* 0041eba0 PUSH 0x41 */
        uint32_t v_ = 0x41u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x41eba2u; recomp_jump(c, 0x41ebf9u); return; }  /* 0041eba2 JE 0x41ebf9 */
    c->eip = 0x41eba2u; recomp_jump(c, 0x41eba4u); return;
}
__attribute__((noinline)) void fn_0041eba4(X86 *RECOMP_CTX c) {
    {   /* 0041eba4 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41eba9u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41eba4u; recomp_jump(c, 0x41eba9u); return;
}
__attribute__((noinline)) void fn_0041eba9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041eba9 MOV ESI,EAX */
    {   /* 0041ebab TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41ebadu; recomp_jump(c, 0x41ebe2u); return; }  /* 0041ebad JNE 0x41ebe2 */
    c->eip = 0x41ebadu; recomp_jump(c, 0x41ebafu); return;
}
__attribute__((noinline)) void fn_0041ebaf(X86 *RECOMP_CTX c) {
    {   /* 0041ebaf PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ebb1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ebb6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41ebb1u; recomp_jump(c, 0x41ebb6u); return;
}
__attribute__((noinline)) void fn_0041ebb6(X86 *RECOMP_CTX c) {
    {   /* 0041ebb6 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0041ebb9 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0041ebbd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0041ebbf MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x41ebc3u; recomp_jump(c, 0x41ebceu); return; }  /* 0041ebc3 JE 0x41ebce */
    c->eip = 0x41ebc3u; recomp_jump(c, 0x41ebc5u); return;
}
__attribute__((noinline)) void fn_0041ebc5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041ebc5 MOV ECX,EAX */
    {   /* 0041ebc7 CALL 0x428cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ebccu);
        recomp_call(c, 0x428cb0u);
    }
    c->eip = 0x41ebc7u; recomp_jump(c, 0x41ebccu); return;
}
__attribute__((noinline)) void fn_0041ebcc(X86 *RECOMP_CTX c) {
    c->eip = 0x41ebccu; recomp_jump(c, 0x41ebd0u); return;  /* 0041ebcc JMP 0x41ebd0 */
}
__attribute__((noinline)) void fn_0041ebce(X86 *RECOMP_CTX c) {
    {   /* 0041ebce XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41ebceu; recomp_jump(c, 0x41ebd0u); return;
}
__attribute__((noinline)) void fn_0041ebd0(X86 *RECOMP_CTX c) {
    {   /* 0041ebd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041ebd1 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041ebd3 MOV dword ptr [ESP + 0x18],0xffffffff */
    c->r[6] = c->r[0];  /* 0041ebdb MOV ESI,EAX */
    {   /* 0041ebdd CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ebe2u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41ebddu; recomp_jump(c, 0x41ebe2u); return;
}
__attribute__((noinline)) void fn_0041ebe2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0041ebe2 MOV dword ptr [ESI + 0xc],EBX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041ebe5 MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ebe9 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ebf0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041ebf1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041ebf2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0041ebf3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ebf6 RET 0x4 */
}
__attribute__((noinline)) void fn_0041ebf9(X86 *RECOMP_CTX c) {
    {   /* 0041ebf9 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ebfeu);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41ebf9u; recomp_jump(c, 0x41ebfeu); return;
}
__attribute__((noinline)) void fn_0041ebfe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041ebfe MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0041ec02 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041ec03 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ec04 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ec0b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0041ec0c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ec0f RET 0x4 */
}
__attribute__((noinline)) void fn_0041ec20(X86 *RECOMP_CTX c) {
    {   /* 0041ec20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ec21 PUSH 0x42 */
        uint32_t v_ = 0x42u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ec23 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041ec25 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ec2au);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ec25u; recomp_jump(c, 0x41ec2au); return;
}
__attribute__((noinline)) void fn_0041ec2a(X86 *RECOMP_CTX c) {
    {   /* 0041ec2a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ec2cu; recomp_jump(c, 0x41ec33u); return; }  /* 0041ec2c JE 0x41ec33 */
    c->eip = 0x41ec2cu; recomp_jump(c, 0x41ec2eu); return;
}
__attribute__((noinline)) void fn_0041ec2e(X86 *RECOMP_CTX c) {
    {   /* 0041ec2e ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 0041ec31 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ec32 RET */
}
__attribute__((noinline)) void fn_0041ec33(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0041ec33 MOV EAX,ESI */
    {   /* 0041ec35 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ec36 RET */
}
__attribute__((noinline)) void fn_0041ec40(X86 *RECOMP_CTX c) {
    {   /* 0041ec40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ec41 PUSH 0x42 */
        uint32_t v_ = 0x42u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041ec43 MOV ESI,ECX */
    {   /* 0041ec45 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ec4au);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ec45u; recomp_jump(c, 0x41ec4au); return;
}
__attribute__((noinline)) void fn_0041ec4a(X86 *RECOMP_CTX c) {
    {   /* 0041ec4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ec4cu; recomp_jump(c, 0x41ec57u); return; }  /* 0041ec4c JE 0x41ec57 */
    c->eip = 0x41ec4cu; recomp_jump(c, 0x41ec4eu); return;
}
__attribute__((noinline)) void fn_0041ec4e(X86 *RECOMP_CTX c) {
    {   /* 0041ec4e PUSH 0x42 */
        uint32_t v_ = 0x42u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041ec50 MOV ECX,ESI */
    {   /* 0041ec52 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ec57u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41ec52u; recomp_jump(c, 0x41ec57u); return;
}
__attribute__((noinline)) void fn_0041ec57(X86 *RECOMP_CTX c) {
    {   /* 0041ec57 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ec58 RET */
}
__attribute__((noinline)) void fn_0041ec60(X86 *RECOMP_CTX c) {
    {   /* 0041ec60 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ec62 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ec67u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ec62u; recomp_jump(c, 0x41ec67u); return;
}
__attribute__((noinline)) void fn_0041ec67(X86 *RECOMP_CTX c) {
    {   /* 0041ec67 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ec69u; recomp_jump(c, 0x41ec6fu); return; }  /* 0041ec69 JE 0x41ec6f */
    c->eip = 0x41ec69u; recomp_jump(c, 0x41ec6bu); return;
}
__attribute__((noinline)) void fn_0041ec6b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041ec6b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ec6e RET */
}
__attribute__((noinline)) void fn_0041ec6f(X86 *RECOMP_CTX c) {
    {   /* 0041ec6f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ec71 RET */
}
__attribute__((noinline)) void fn_0041ec80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041ec80 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041ec86 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ec88 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ec8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041ec8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041ec95 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ec96 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0041ec97 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0041ec9b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0041ec9d MOV ESI,ECX */
    {   /* 0041ec9f PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x41eca1u; recomp_jump(c, 0x41ed0du); return; }  /* 0041eca1 JE 0x41ed0d */
    c->eip = 0x41eca1u; recomp_jump(c, 0x41eca3u); return;
}
__attribute__((noinline)) void fn_0041eca3(X86 *RECOMP_CTX c) {
    {   /* 0041eca3 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41eca8u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41eca3u; recomp_jump(c, 0x41eca8u); return;
}
__attribute__((noinline)) void fn_0041eca8(X86 *RECOMP_CTX c) {
    {   /* 0041eca8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ecaau; recomp_jump(c, 0x41ecc2u); return; }  /* 0041ecaa JE 0x41ecc2 */
    c->eip = 0x41ecaau; recomp_jump(c, 0x41ecacu); return;
}
__attribute__((noinline)) void fn_0041ecac(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041ecac MOV dword ptr [EAX + 0xc],EDI */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ecaf MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ecb3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ecba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041ecbb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041ecbc ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ecbf RET 0x4 */
}
__attribute__((noinline)) void fn_0041ecc2(X86 *RECOMP_CTX c) {
    {   /* 0041ecc2 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ecc4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ecc9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41ecc4u; recomp_jump(c, 0x41ecc9u); return;
}
__attribute__((noinline)) void fn_0041ecc9(X86 *RECOMP_CTX c) {
    {   /* 0041ecc9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041eccc MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041ecd0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041ecd2 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41ecdau; recomp_jump(c, 0x41ece5u); return; }  /* 0041ecda JE 0x41ece5 */
    c->eip = 0x41ecdau; recomp_jump(c, 0x41ecdcu); return;
}
__attribute__((noinline)) void fn_0041ecdc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041ecdc MOV ECX,EAX */
    {   /* 0041ecde CALL 0x41c450 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ece3u);
        recomp_call(c, 0x41c450u);
    }
    c->eip = 0x41ecdeu; recomp_jump(c, 0x41ece3u); return;
}
__attribute__((noinline)) void fn_0041ece3(X86 *RECOMP_CTX c) {
    c->eip = 0x41ece3u; recomp_jump(c, 0x41ece7u); return;  /* 0041ece3 JMP 0x41ece7 */
}
__attribute__((noinline)) void fn_0041ece5(X86 *RECOMP_CTX c) {
    {   /* 0041ece5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41ece5u; recomp_jump(c, 0x41ece7u); return;
}
__attribute__((noinline)) void fn_0041ece7(X86 *RECOMP_CTX c) {
    {   /* 0041ece7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041ece8 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041ecea MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041ecf2 MOV dword ptr [EAX + 0xc],EDI */
    {   /* 0041ecf5 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ecfau);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41ecf5u; recomp_jump(c, 0x41ecfau); return;
}
__attribute__((noinline)) void fn_0041ecfa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ecfa MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ecfe MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ed05 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041ed06 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041ed07 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ed0a RET 0x4 */
}
__attribute__((noinline)) void fn_0041ed0d(X86 *RECOMP_CTX c) {
    {   /* 0041ed0d CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ed12u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41ed0du; recomp_jump(c, 0x41ed12u); return;
}
__attribute__((noinline)) void fn_0041ed12(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ed12 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041ed16 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ed17 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ed1e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041ed1f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ed22 RET 0x4 */
}
__attribute__((noinline)) void fn_0041ed30(X86 *RECOMP_CTX c) {
    {   /* 0041ed30 PUSH 0x43 */
        uint32_t v_ = 0x43u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ed32 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ed37u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ed32u; recomp_jump(c, 0x41ed37u); return;
}
__attribute__((noinline)) void fn_0041ed37(X86 *RECOMP_CTX c) {
    {   /* 0041ed37 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ed39u; recomp_jump(c, 0x41ed3fu); return; }  /* 0041ed39 JE 0x41ed3f */
    c->eip = 0x41ed39u; recomp_jump(c, 0x41ed3bu); return;
}
__attribute__((noinline)) void fn_0041ed3b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041ed3b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ed3e RET */
}
__attribute__((noinline)) void fn_0041ed3f(X86 *RECOMP_CTX c) {
    {   /* 0041ed3f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ed41 RET */
}
__attribute__((noinline)) void fn_0041ed50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041ed50 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041ed56 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ed58 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ed5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041ed5e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041ed65 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ed66 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0041ed67 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0041ed6b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0041ed6d MOV ESI,ECX */
    {   /* 0041ed6f PUSH 0x43 */
        uint32_t v_ = 0x43u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x41ed71u; recomp_jump(c, 0x41edddu); return; }  /* 0041ed71 JE 0x41eddd */
    c->eip = 0x41ed71u; recomp_jump(c, 0x41ed73u); return;
}
__attribute__((noinline)) void fn_0041ed73(X86 *RECOMP_CTX c) {
    {   /* 0041ed73 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ed78u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ed73u; recomp_jump(c, 0x41ed78u); return;
}
__attribute__((noinline)) void fn_0041ed78(X86 *RECOMP_CTX c) {
    {   /* 0041ed78 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ed7au; recomp_jump(c, 0x41ed92u); return; }  /* 0041ed7a JE 0x41ed92 */
    c->eip = 0x41ed7au; recomp_jump(c, 0x41ed7cu); return;
}
__attribute__((noinline)) void fn_0041ed7c(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041ed7c MOV dword ptr [EAX + 0xc],EDI */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ed7f MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ed83 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ed8a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041ed8b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041ed8c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ed8f RET 0x4 */
}
__attribute__((noinline)) void fn_0041ed92(X86 *RECOMP_CTX c) {
    {   /* 0041ed92 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ed94 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ed99u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41ed94u; recomp_jump(c, 0x41ed99u); return;
}
__attribute__((noinline)) void fn_0041ed99(X86 *RECOMP_CTX c) {
    {   /* 0041ed99 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041ed9c MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041eda0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041eda2 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41edaau; recomp_jump(c, 0x41edb5u); return; }  /* 0041edaa JE 0x41edb5 */
    c->eip = 0x41edaau; recomp_jump(c, 0x41edacu); return;
}
__attribute__((noinline)) void fn_0041edac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041edac MOV ECX,EAX */
    {   /* 0041edae CALL 0x4288b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41edb3u);
        recomp_call(c, 0x4288b0u);
    }
    c->eip = 0x41edaeu; recomp_jump(c, 0x41edb3u); return;
}
__attribute__((noinline)) void fn_0041edb3(X86 *RECOMP_CTX c) {
    c->eip = 0x41edb3u; recomp_jump(c, 0x41edb7u); return;  /* 0041edb3 JMP 0x41edb7 */
}
__attribute__((noinline)) void fn_0041edb5(X86 *RECOMP_CTX c) {
    {   /* 0041edb5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41edb5u; recomp_jump(c, 0x41edb7u); return;
}
__attribute__((noinline)) void fn_0041edb7(X86 *RECOMP_CTX c) {
    {   /* 0041edb7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041edb8 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041edba MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041edc2 MOV dword ptr [EAX + 0xc],EDI */
    {   /* 0041edc5 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41edcau);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41edc5u; recomp_jump(c, 0x41edcau); return;
}
__attribute__((noinline)) void fn_0041edca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041edca MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041edce MOV dword ptr FS:[0x0],ECX */
    {   /* 0041edd5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041edd6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041edd7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041edda RET 0x4 */
}
__attribute__((noinline)) void fn_0041eddd(X86 *RECOMP_CTX c) {
    {   /* 0041eddd CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ede2u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41edddu; recomp_jump(c, 0x41ede2u); return;
}
__attribute__((noinline)) void fn_0041ede2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ede2 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041ede6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ede7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041edee POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041edef ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041edf2 RET 0x4 */
}
__attribute__((noinline)) void fn_0041ee00(X86 *RECOMP_CTX c) {
    {   /* 0041ee00 PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ee02 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ee07u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ee02u; recomp_jump(c, 0x41ee07u); return;
}
__attribute__((noinline)) void fn_0041ee07(X86 *RECOMP_CTX c) {
    {   /* 0041ee07 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ee09u; recomp_jump(c, 0x41ee0fu); return; }  /* 0041ee09 JE 0x41ee0f */
    c->eip = 0x41ee09u; recomp_jump(c, 0x41ee0bu); return;
}
__attribute__((noinline)) void fn_0041ee0b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041ee0b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ee0e RET */
}
__attribute__((noinline)) void fn_0041ee0f(X86 *RECOMP_CTX c) {
    {   /* 0041ee0f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041ee11 RET */
}
__attribute__((noinline)) void fn_0041ee20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041ee20 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041ee26 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ee28 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ee2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041ee2e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041ee35 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ee36 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0041ee37 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0041ee3b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0041ee3d MOV ESI,ECX */
    {   /* 0041ee3f PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x41ee41u; recomp_jump(c, 0x41eeadu); return; }  /* 0041ee41 JE 0x41eead */
    c->eip = 0x41ee41u; recomp_jump(c, 0x41ee43u); return;
}
__attribute__((noinline)) void fn_0041ee43(X86 *RECOMP_CTX c) {
    {   /* 0041ee43 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ee48u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ee43u; recomp_jump(c, 0x41ee48u); return;
}
__attribute__((noinline)) void fn_0041ee48(X86 *RECOMP_CTX c) {
    {   /* 0041ee48 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ee4au; recomp_jump(c, 0x41ee62u); return; }  /* 0041ee4a JE 0x41ee62 */
    c->eip = 0x41ee4au; recomp_jump(c, 0x41ee4cu); return;
}
__attribute__((noinline)) void fn_0041ee4c(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041ee4c MOV dword ptr [EAX + 0xc],EDI */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ee4f MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ee53 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ee5a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041ee5b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041ee5c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ee5f RET 0x4 */
}
__attribute__((noinline)) void fn_0041ee62(X86 *RECOMP_CTX c) {
    {   /* 0041ee62 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ee64 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ee69u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41ee64u; recomp_jump(c, 0x41ee69u); return;
}
__attribute__((noinline)) void fn_0041ee69(X86 *RECOMP_CTX c) {
    {   /* 0041ee69 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041ee6c MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041ee70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041ee72 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41ee7au; recomp_jump(c, 0x41ee85u); return; }  /* 0041ee7a JE 0x41ee85 */
    c->eip = 0x41ee7au; recomp_jump(c, 0x41ee7cu); return;
}
__attribute__((noinline)) void fn_0041ee7c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041ee7c MOV ECX,EAX */
    {   /* 0041ee7e CALL 0x428910 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ee83u);
        recomp_call(c, 0x428910u);
    }
    c->eip = 0x41ee7eu; recomp_jump(c, 0x41ee83u); return;
}
__attribute__((noinline)) void fn_0041ee83(X86 *RECOMP_CTX c) {
    c->eip = 0x41ee83u; recomp_jump(c, 0x41ee87u); return;  /* 0041ee83 JMP 0x41ee87 */
}
__attribute__((noinline)) void fn_0041ee85(X86 *RECOMP_CTX c) {
    {   /* 0041ee85 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41ee85u; recomp_jump(c, 0x41ee87u); return;
}
__attribute__((noinline)) void fn_0041ee87(X86 *RECOMP_CTX c) {
    {   /* 0041ee87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041ee88 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041ee8a MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041ee92 MOV dword ptr [EAX + 0xc],EDI */
    {   /* 0041ee95 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ee9au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41ee95u; recomp_jump(c, 0x41ee9au); return;
}
__attribute__((noinline)) void fn_0041ee9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ee9a MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ee9e MOV dword ptr FS:[0x0],ECX */
    {   /* 0041eea5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041eea6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041eea7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041eeaa RET 0x4 */
}
__attribute__((noinline)) void fn_0041eead(X86 *RECOMP_CTX c) {
    {   /* 0041eead CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41eeb2u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41eeadu; recomp_jump(c, 0x41eeb2u); return;
}
__attribute__((noinline)) void fn_0041eeb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041eeb2 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041eeb6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041eeb7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041eebe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041eebf ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041eec2 RET 0x4 */
}
__attribute__((noinline)) void fn_0041eed0(X86 *RECOMP_CTX c) {
    {   /* 0041eed0 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eed2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41eed7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41eed2u; recomp_jump(c, 0x41eed7u); return;
}
__attribute__((noinline)) void fn_0041eed7(X86 *RECOMP_CTX c) {
    {   /* 0041eed7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41eed9u; recomp_jump(c, 0x41eedfu); return; }  /* 0041eed9 JE 0x41eedf */
    c->eip = 0x41eed9u; recomp_jump(c, 0x41eedbu); return;
}
__attribute__((noinline)) void fn_0041eedb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041eedb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041eede RET */
}
__attribute__((noinline)) void fn_0041eedf(X86 *RECOMP_CTX c) {
    {   /* 0041eedf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041eee1 RET */
}
__attribute__((noinline)) void fn_0041eef0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041eef0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041eef6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eef8 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041eefd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041eefe MOV dword ptr FS:[0x0],ESP */
    {   /* 0041ef05 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ef06 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0041ef07 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0041ef0b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0041ef0d MOV ESI,ECX */
    {   /* 0041ef0f PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x41ef11u; recomp_jump(c, 0x41ef7du); return; }  /* 0041ef11 JE 0x41ef7d */
    c->eip = 0x41ef11u; recomp_jump(c, 0x41ef13u); return;
}
__attribute__((noinline)) void fn_0041ef13(X86 *RECOMP_CTX c) {
    {   /* 0041ef13 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ef18u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ef13u; recomp_jump(c, 0x41ef18u); return;
}
__attribute__((noinline)) void fn_0041ef18(X86 *RECOMP_CTX c) {
    {   /* 0041ef18 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41ef1au; recomp_jump(c, 0x41ef32u); return; }  /* 0041ef1a JE 0x41ef32 */
    c->eip = 0x41ef1au; recomp_jump(c, 0x41ef1cu); return;
}
__attribute__((noinline)) void fn_0041ef1c(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041ef1c MOV dword ptr [EAX + 0xc],EDI */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ef1f MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ef23 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ef2a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041ef2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041ef2c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ef2f RET 0x4 */
}
__attribute__((noinline)) void fn_0041ef32(X86 *RECOMP_CTX c) {
    {   /* 0041ef32 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ef34 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ef39u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41ef34u; recomp_jump(c, 0x41ef39u); return;
}
__attribute__((noinline)) void fn_0041ef39(X86 *RECOMP_CTX c) {
    {   /* 0041ef39 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041ef3c MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041ef40 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041ef42 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41ef4au; recomp_jump(c, 0x41ef55u); return; }  /* 0041ef4a JE 0x41ef55 */
    c->eip = 0x41ef4au; recomp_jump(c, 0x41ef4cu); return;
}
__attribute__((noinline)) void fn_0041ef4c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041ef4c MOV ECX,EAX */
    {   /* 0041ef4e CALL 0x4289d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ef53u);
        recomp_call(c, 0x4289d0u);
    }
    c->eip = 0x41ef4eu; recomp_jump(c, 0x41ef53u); return;
}
__attribute__((noinline)) void fn_0041ef53(X86 *RECOMP_CTX c) {
    c->eip = 0x41ef53u; recomp_jump(c, 0x41ef57u); return;  /* 0041ef53 JMP 0x41ef57 */
}
__attribute__((noinline)) void fn_0041ef55(X86 *RECOMP_CTX c) {
    {   /* 0041ef55 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41ef55u; recomp_jump(c, 0x41ef57u); return;
}
__attribute__((noinline)) void fn_0041ef57(X86 *RECOMP_CTX c) {
    {   /* 0041ef57 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041ef58 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041ef5a MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041ef62 MOV dword ptr [EAX + 0xc],EDI */
    {   /* 0041ef65 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ef6au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41ef65u; recomp_jump(c, 0x41ef6au); return;
}
__attribute__((noinline)) void fn_0041ef6a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ef6a MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ef6e MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ef75 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041ef76 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041ef77 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ef7a RET 0x4 */
}
__attribute__((noinline)) void fn_0041ef7d(X86 *RECOMP_CTX c) {
    {   /* 0041ef7d CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ef82u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41ef7du; recomp_jump(c, 0x41ef82u); return;
}
__attribute__((noinline)) void fn_0041ef82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041ef82 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041ef86 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041ef87 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041ef8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041ef8f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041ef92 RET 0x4 */
}
__attribute__((noinline)) void fn_0041efa0(X86 *RECOMP_CTX c) {
    {   /* 0041efa0 PUSH 0x58 */
        uint32_t v_ = 0x58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041efa2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41efa7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41efa2u; recomp_jump(c, 0x41efa7u); return;
}
__attribute__((noinline)) void fn_0041efa7(X86 *RECOMP_CTX c) {
    {   /* 0041efa7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41efa9u; recomp_jump(c, 0x41efafu); return; }  /* 0041efa9 JE 0x41efaf */
    c->eip = 0x41efa9u; recomp_jump(c, 0x41efabu); return;
}
__attribute__((noinline)) void fn_0041efab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041efab MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041efae RET */
}
__attribute__((noinline)) void fn_0041efaf(X86 *RECOMP_CTX c) {
    {   /* 0041efaf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041efb1 RET */
}
__attribute__((noinline)) void fn_0041efc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041efc0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041efc6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041efc8 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041efcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041efce MOV dword ptr FS:[0x0],ESP */
    {   /* 0041efd5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041efd6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0041efd7 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0041efdb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0041efdd MOV ESI,ECX */
    {   /* 0041efdf PUSH 0x58 */
        uint32_t v_ = 0x58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x41efe1u; recomp_jump(c, 0x41f04du); return; }  /* 0041efe1 JE 0x41f04d */
    c->eip = 0x41efe1u; recomp_jump(c, 0x41efe3u); return;
}
__attribute__((noinline)) void fn_0041efe3(X86 *RECOMP_CTX c) {
    {   /* 0041efe3 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41efe8u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41efe3u; recomp_jump(c, 0x41efe8u); return;
}
__attribute__((noinline)) void fn_0041efe8(X86 *RECOMP_CTX c) {
    {   /* 0041efe8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41efeau; recomp_jump(c, 0x41f002u); return; }  /* 0041efea JE 0x41f002 */
    c->eip = 0x41efeau; recomp_jump(c, 0x41efecu); return;
}
__attribute__((noinline)) void fn_0041efec(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041efec MOV dword ptr [EAX + 0xc],EDI */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041efef MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041eff3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041effa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041effb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041effc ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041efff RET 0x4 */
}
__attribute__((noinline)) void fn_0041f002(X86 *RECOMP_CTX c) {
    {   /* 0041f002 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f004 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f009u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f004u; recomp_jump(c, 0x41f009u); return;
}
__attribute__((noinline)) void fn_0041f009(X86 *RECOMP_CTX c) {
    {   /* 0041f009 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041f00c MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041f010 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041f012 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41f01au; recomp_jump(c, 0x41f025u); return; }  /* 0041f01a JE 0x41f025 */
    c->eip = 0x41f01au; recomp_jump(c, 0x41f01cu); return;
}
__attribute__((noinline)) void fn_0041f01c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f01c MOV ECX,EAX */
    {   /* 0041f01e CALL 0x428970 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f023u);
        recomp_call(c, 0x428970u);
    }
    c->eip = 0x41f01eu; recomp_jump(c, 0x41f023u); return;
}
__attribute__((noinline)) void fn_0041f023(X86 *RECOMP_CTX c) {
    c->eip = 0x41f023u; recomp_jump(c, 0x41f027u); return;  /* 0041f023 JMP 0x41f027 */
}
__attribute__((noinline)) void fn_0041f025(X86 *RECOMP_CTX c) {
    {   /* 0041f025 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f025u; recomp_jump(c, 0x41f027u); return;
}
__attribute__((noinline)) void fn_0041f027(X86 *RECOMP_CTX c) {
    {   /* 0041f027 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041f028 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041f02a MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041f032 MOV dword ptr [EAX + 0xc],EDI */
    {   /* 0041f035 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f03au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f035u; recomp_jump(c, 0x41f03au); return;
}
__attribute__((noinline)) void fn_0041f03a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041f03a MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f03e MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f045 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f046 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f047 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f04a RET 0x4 */
}
__attribute__((noinline)) void fn_0041f04d(X86 *RECOMP_CTX c) {
    {   /* 0041f04d CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f052u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41f04du; recomp_jump(c, 0x41f052u); return;
}
__attribute__((noinline)) void fn_0041f052(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041f052 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041f056 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f057 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f05e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f05f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f062 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f070(X86 *RECOMP_CTX c) {
    {   /* 0041f070 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f072 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041f077 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f07d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f07e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f085 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f086 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f087 PUSH 0x5a */
        uint32_t v_ = 0x5au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041f089 MOV ESI,ECX */
    {   /* 0041f08b CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f090u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f08bu; recomp_jump(c, 0x41f090u); return;
}
__attribute__((noinline)) void fn_0041f090(X86 *RECOMP_CTX c) {
    {   /* 0041f090 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f092u; recomp_jump(c, 0x41f0adu); return; }  /* 0041f092 JE 0x41f0ad */
    c->eip = 0x41f092u; recomp_jump(c, 0x41f094u); return;
}
__attribute__((noinline)) void fn_0041f094(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0041f094 MOV CL,byte ptr [ESP + 0x18] */
    wr8((c->r[0] + 0xcu), (uint8_t)((uint8_t)c->r[1]));  /* 0041f098 MOV byte ptr [EAX + 0xc],CL */
    {   /* 0041f09b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f09c MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f0a0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f0a7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f0aa RET 0x4 */
}
__attribute__((noinline)) void fn_0041f0ad(X86 *RECOMP_CTX c) {
    {   /* 0041f0ad PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f0af CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f0b4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f0afu; recomp_jump(c, 0x41f0b4u); return;
}
__attribute__((noinline)) void fn_0041f0b4(X86 *RECOMP_CTX c) {
    {   /* 0041f0b4 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041f0b7 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041f0bb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041f0bd MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41f0c5u; recomp_jump(c, 0x41f0d5u); return; }  /* 0041f0c5 JE 0x41f0d5 */
    c->eip = 0x41f0c5u; recomp_jump(c, 0x41f0c7u); return;
}
__attribute__((noinline)) void fn_0041f0c7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041f0c7 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0041f0cb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041f0cc MOV ECX,EAX */
    {   /* 0041f0ce CALL 0x428df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f0d3u);
        recomp_call(c, 0x428df0u);
    }
    c->eip = 0x41f0ceu; recomp_jump(c, 0x41f0d3u); return;
}
__attribute__((noinline)) void fn_0041f0d3(X86 *RECOMP_CTX c) {
    c->eip = 0x41f0d3u; recomp_jump(c, 0x41f0d7u); return;  /* 0041f0d3 JMP 0x41f0d7 */
}
__attribute__((noinline)) void fn_0041f0d5(X86 *RECOMP_CTX c) {
    {   /* 0041f0d5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f0d5u; recomp_jump(c, 0x41f0d7u); return;
}
__attribute__((noinline)) void fn_0041f0d7(X86 *RECOMP_CTX c) {
    {   /* 0041f0d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041f0d8 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041f0da MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041f0e2 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f0e7u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f0e2u; recomp_jump(c, 0x41f0e7u); return;
}
__attribute__((noinline)) void fn_0041f0e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041f0e7 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041f0eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f0ec MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f0f3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f0f6 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f100(X86 *RECOMP_CTX c) {
    {   /* 0041f100 PUSH 0x5a */
        uint32_t v_ = 0x5au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f102 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f107u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41f102u; recomp_jump(c, 0x41f107u); return;
}
__attribute__((noinline)) void fn_0041f107(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f107 RET */
}
__attribute__((noinline)) void fn_0041f110(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0xeu))) & 0xffu);  /* 0041f110 MOV AL,byte ptr [ECX + 0xe] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x5u)) & 0xffu);  /* 0041f113 SHR AL,0x5 */
    {   /* 0041f116 AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f118 RET */
}
__attribute__((noinline)) void fn_0041f120(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041f120 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f126 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f128 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f12d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0041f12e MOV AL,byte ptr [ESP + 0x10] */
    {   /* 0041f132 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f134 MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f13b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041f13c MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x41f13eu; recomp_jump(c, 0x41f18fu); return; }  /* 0041f13e JE 0x41f18f */
    c->eip = 0x41f13eu; recomp_jump(c, 0x41f140u); return;
}
__attribute__((noinline)) void fn_0041f140(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0xeu)));  /* 0041f140 MOVZX EAX,byte ptr [ESI + 0xe] */
    {   /* 0041f144 TEST AL,0x20 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41f146u; recomp_jump(c, 0x41f198u); return; }  /* 0041f146 JNE 0x41f198 */
    c->eip = 0x41f146u; recomp_jump(c, 0x41f148u); return;
}
__attribute__((noinline)) void fn_0041f148(X86 *RECOMP_CTX c) {
    {   /* 0041f148 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f14a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f14fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f14au; recomp_jump(c, 0x41f14fu); return;
}
__attribute__((noinline)) void fn_0041f14f(X86 *RECOMP_CTX c) {
    {   /* 0041f14f ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0041f152 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0041f156 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0041f158 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x41f160u; recomp_jump(c, 0x41f16bu); return; }  /* 0041f160 JE 0x41f16b */
    c->eip = 0x41f160u; recomp_jump(c, 0x41f162u); return;
}
__attribute__((noinline)) void fn_0041f162(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f162 MOV ECX,EAX */
    {   /* 0041f164 CALL 0x427ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f169u);
        recomp_call(c, 0x427ae0u);
    }
    c->eip = 0x41f164u; recomp_jump(c, 0x41f169u); return;
}
__attribute__((noinline)) void fn_0041f169(X86 *RECOMP_CTX c) {
    c->eip = 0x41f169u; recomp_jump(c, 0x41f16du); return;  /* 0041f169 JMP 0x41f16d */
}
__attribute__((noinline)) void fn_0041f16b(X86 *RECOMP_CTX c) {
    {   /* 0041f16b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f16bu; recomp_jump(c, 0x41f16du); return;
}
__attribute__((noinline)) void fn_0041f16d(X86 *RECOMP_CTX c) {
    {   /* 0041f16d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041f16e MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0041f170 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0041f178 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f17du);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f178u; recomp_jump(c, 0x41f17du); return;
}
__attribute__((noinline)) void fn_0041f17d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f17d MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f181 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f188 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f189 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f18c RET 0x4 */
}
__attribute__((noinline)) void fn_0041f18f(X86 *RECOMP_CTX c) {
    {   /* 0041f18f PUSH 0x35 */
        uint32_t v_ = 0x35u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041f191 MOV ECX,ESI */
    {   /* 0041f193 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f198u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41f193u; recomp_jump(c, 0x41f198u); return;
}
__attribute__((noinline)) void fn_0041f198(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f198 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f19c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f1a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f1a4 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f1a7 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f1b0(X86 *RECOMP_CTX c) {
    {   /* 0041f1b0 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f1b2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f1b7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f1b2u; recomp_jump(c, 0x41f1b7u); return;
}
__attribute__((noinline)) void fn_0041f1b7(X86 *RECOMP_CTX c) {
    {   /* 0041f1b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f1b9u; recomp_jump(c, 0x41f1bfu); return; }  /* 0041f1b9 JE 0x41f1bf */
    c->eip = 0x41f1b9u; recomp_jump(c, 0x41f1bbu); return;
}
__attribute__((noinline)) void fn_0041f1bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041f1bb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f1be RET */
}
__attribute__((noinline)) void fn_0041f1bf(X86 *RECOMP_CTX c) {
    {   /* 0041f1bf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f1c1 RET */
}
__attribute__((noinline)) void fn_0041f1d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041f1d0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f1d6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f1d8 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f1dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f1de MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f1e5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f1e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0041f1e7 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0041f1eb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0041f1ed MOV ESI,ECX */
    {   /* 0041f1ef PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x41f1f1u; recomp_jump(c, 0x41f25du); return; }  /* 0041f1f1 JE 0x41f25d */
    c->eip = 0x41f1f1u; recomp_jump(c, 0x41f1f3u); return;
}
__attribute__((noinline)) void fn_0041f1f3(X86 *RECOMP_CTX c) {
    {   /* 0041f1f3 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f1f8u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f1f3u; recomp_jump(c, 0x41f1f8u); return;
}
__attribute__((noinline)) void fn_0041f1f8(X86 *RECOMP_CTX c) {
    {   /* 0041f1f8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f1fau; recomp_jump(c, 0x41f212u); return; }  /* 0041f1fa JE 0x41f212 */
    c->eip = 0x41f1fau; recomp_jump(c, 0x41f1fcu); return;
}
__attribute__((noinline)) void fn_0041f1fc(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041f1fc MOV dword ptr [EAX + 0xc],EDI */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041f1ff MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f203 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f20a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f20b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f20c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f20f RET 0x4 */
}
__attribute__((noinline)) void fn_0041f212(X86 *RECOMP_CTX c) {
    {   /* 0041f212 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f214 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f219u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f214u; recomp_jump(c, 0x41f219u); return;
}
__attribute__((noinline)) void fn_0041f219(X86 *RECOMP_CTX c) {
    {   /* 0041f219 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041f21c MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041f220 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041f222 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41f22au; recomp_jump(c, 0x41f235u); return; }  /* 0041f22a JE 0x41f235 */
    c->eip = 0x41f22au; recomp_jump(c, 0x41f22cu); return;
}
__attribute__((noinline)) void fn_0041f22c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f22c MOV ECX,EAX */
    {   /* 0041f22e CALL 0x41c570 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f233u);
        recomp_call(c, 0x41c570u);
    }
    c->eip = 0x41f22eu; recomp_jump(c, 0x41f233u); return;
}
__attribute__((noinline)) void fn_0041f233(X86 *RECOMP_CTX c) {
    c->eip = 0x41f233u; recomp_jump(c, 0x41f237u); return;  /* 0041f233 JMP 0x41f237 */
}
__attribute__((noinline)) void fn_0041f235(X86 *RECOMP_CTX c) {
    {   /* 0041f235 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f235u; recomp_jump(c, 0x41f237u); return;
}
__attribute__((noinline)) void fn_0041f237(X86 *RECOMP_CTX c) {
    {   /* 0041f237 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041f238 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041f23a MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041f242 MOV dword ptr [EAX + 0xc],EDI */
    {   /* 0041f245 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f24au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f245u; recomp_jump(c, 0x41f24au); return;
}
__attribute__((noinline)) void fn_0041f24a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041f24a MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f24e MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f255 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f256 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f257 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f25a RET 0x4 */
}
__attribute__((noinline)) void fn_0041f25d(X86 *RECOMP_CTX c) {
    {   /* 0041f25d CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f262u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41f25du; recomp_jump(c, 0x41f262u); return;
}
__attribute__((noinline)) void fn_0041f262(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041f262 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041f266 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f267 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f26e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f26f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f272 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f280(X86 *RECOMP_CTX c) {
    {   /* 0041f280 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f282 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f287u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f282u; recomp_jump(c, 0x41f287u); return;
}
__attribute__((noinline)) void fn_0041f287(X86 *RECOMP_CTX c) {
    {   /* 0041f287 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f289u; recomp_jump(c, 0x41f28fu); return; }  /* 0041f289 JE 0x41f28f */
    c->eip = 0x41f289u; recomp_jump(c, 0x41f28bu); return;
}
__attribute__((noinline)) void fn_0041f28b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041f28b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f28e RET */
}
__attribute__((noinline)) void fn_0041f28f(X86 *RECOMP_CTX c) {
    {   /* 0041f28f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f291 RET */
}
__attribute__((noinline)) void fn_0041f2a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041f2a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f2a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f2a8 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f2ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f2ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f2b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0041f2b6 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0041f2ba TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041f2bc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f2bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041f2be MOV EDI,ECX */
    {   /* 0041f2c0 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x41f2c2u; recomp_jump(c, 0x41f33fu); return; }  /* 0041f2c2 JE 0x41f33f */
    c->eip = 0x41f2c2u; recomp_jump(c, 0x41f2c4u); return;
}
__attribute__((noinline)) void fn_0041f2c4(X86 *RECOMP_CTX c) {
    {   /* 0041f2c4 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f2c9u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f2c4u; recomp_jump(c, 0x41f2c9u); return;
}
__attribute__((noinline)) void fn_0041f2c9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041f2c9 MOV ESI,EAX */
    {   /* 0041f2cb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f2cdu; recomp_jump(c, 0x41f2f3u); return; }  /* 0041f2cd JE 0x41f2f3 */
    c->eip = 0x41f2cdu; recomp_jump(c, 0x41f2cfu); return;
}
__attribute__((noinline)) void fn_0041f2cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0041f2cf MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0041f2d2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f2d4u; recomp_jump(c, 0x41f2dcu); return; }  /* 0041f2d4 JE 0x41f2dc */
    c->eip = 0x41f2d4u; recomp_jump(c, 0x41f2d6u); return;
}
__attribute__((noinline)) void fn_0041f2d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0041f2d6 MOV EAX,dword ptr [ECX] */
    {   /* 0041f2d8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f2da CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x41f2dcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41f2dau; recomp_jump(c, 0x41f2dcu); return;
}
__attribute__((noinline)) void fn_0041f2dc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0041f2dc MOV dword ptr [ESI + 0xc],EBX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041f2df MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f2e3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f2ea POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f2eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f2ec POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0041f2ed ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f2f0 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f2f3(X86 *RECOMP_CTX c) {
    {   /* 0041f2f3 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f2f5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f2fau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f2f5u; recomp_jump(c, 0x41f2fau); return;
}
__attribute__((noinline)) void fn_0041f2fa(X86 *RECOMP_CTX c) {
    {   /* 0041f2fa ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0041f2fd MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0041f301 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0041f303 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x41f30bu; recomp_jump(c, 0x41f316u); return; }  /* 0041f30b JE 0x41f316 */
    c->eip = 0x41f30bu; recomp_jump(c, 0x41f30du); return;
}
__attribute__((noinline)) void fn_0041f30d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f30d MOV ECX,EAX */
    {   /* 0041f30f CALL 0x41c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f314u);
        recomp_call(c, 0x41c4e0u);
    }
    c->eip = 0x41f30fu; recomp_jump(c, 0x41f314u); return;
}
__attribute__((noinline)) void fn_0041f314(X86 *RECOMP_CTX c) {
    c->eip = 0x41f314u; recomp_jump(c, 0x41f318u); return;  /* 0041f314 JMP 0x41f318 */
}
__attribute__((noinline)) void fn_0041f316(X86 *RECOMP_CTX c) {
    {   /* 0041f316 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f316u; recomp_jump(c, 0x41f318u); return;
}
__attribute__((noinline)) void fn_0041f318(X86 *RECOMP_CTX c) {
    {   /* 0041f318 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041f319 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041f31b MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[3]));  /* 0041f323 MOV dword ptr [EAX + 0xc],EBX */
    {   /* 0041f326 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f32bu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f326u; recomp_jump(c, 0x41f32bu); return;
}
__attribute__((noinline)) void fn_0041f32b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041f32b MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f32f MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f336 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f337 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f338 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0041f339 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f33c RET 0x4 */
}
__attribute__((noinline)) void fn_0041f33f(X86 *RECOMP_CTX c) {
    {   /* 0041f33f CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f344u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41f33fu; recomp_jump(c, 0x41f344u); return;
}
__attribute__((noinline)) void fn_0041f344(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041f344 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0041f348 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f349 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f34a MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f351 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0041f352 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f355 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f360(X86 *RECOMP_CTX c) {
    {   /* 0041f360 PUSH 0x4c */
        uint32_t v_ = 0x4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f362 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f367u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f362u; recomp_jump(c, 0x41f367u); return;
}
__attribute__((noinline)) void fn_0041f367(X86 *RECOMP_CTX c) {
    {   /* 0041f367 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f369u; recomp_jump(c, 0x41f36fu); return; }  /* 0041f369 JE 0x41f36f */
    c->eip = 0x41f369u; recomp_jump(c, 0x41f36bu); return;
}
__attribute__((noinline)) void fn_0041f36b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0041f36b FLD float ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f36e RET */
}
__attribute__((noinline)) void fn_0041f36f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0041f36f FLD float ptr [0xa60f94] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f375 RET */
}
__attribute__((noinline)) void fn_0041f380(X86 *RECOMP_CTX c) {
    {   /* 0041f380 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f382 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041f387 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f38d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f38e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f395 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0041f396 FLD float ptr [0xa60f94] */
    {   /* 0041f39c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0041f39d FLD float ptr [ESP + 0x18] */
    c->r[6] = c->r[1];  /* 0041f3a1 MOV ESI,ECX */
    {   /* 0041f3a3 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 0041f3a5 PUSH 0x4c */
        uint32_t v_ = 0x4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0041f3a7 FNSTSW AX */
    {   /* 0041f3a9 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x41f3acu; recomp_jump(c, 0x41f41eu); return; }  /* 0041f3ac JNP 0x41f41e */
    c->eip = 0x41f3acu; recomp_jump(c, 0x41f3aeu); return;
}
__attribute__((noinline)) void fn_0041f3ae(X86 *RECOMP_CTX c) {
    {   /* 0041f3ae CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f3b3u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f3aeu; recomp_jump(c, 0x41f3b3u); return;
}
__attribute__((noinline)) void fn_0041f3b3(X86 *RECOMP_CTX c) {
    {   /* 0041f3b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f3b5u; recomp_jump(c, 0x41f3d0u); return; }  /* 0041f3b5 JE 0x41f3d0 */
    c->eip = 0x41f3b5u; recomp_jump(c, 0x41f3b7u); return;
}
__attribute__((noinline)) void fn_0041f3b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041f3b7 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0041f3bb MOV dword ptr [EAX + 0xc],ECX */
    {   /* 0041f3be POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f3bf MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f3c3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f3ca ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f3cd RET 0x4 */
}
__attribute__((noinline)) void fn_0041f3d0(X86 *RECOMP_CTX c) {
    {   /* 0041f3d0 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f3d2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f3d7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f3d2u; recomp_jump(c, 0x41f3d7u); return;
}
__attribute__((noinline)) void fn_0041f3d7(X86 *RECOMP_CTX c) {
    {   /* 0041f3d7 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041f3da MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041f3de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041f3e0 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41f3e8u; recomp_jump(c, 0x41f3f3u); return; }  /* 0041f3e8 JE 0x41f3f3 */
    c->eip = 0x41f3e8u; recomp_jump(c, 0x41f3eau); return;
}
__attribute__((noinline)) void fn_0041f3ea(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f3ea MOV ECX,EAX */
    {   /* 0041f3ec CALL 0x41c550 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f3f1u);
        recomp_call(c, 0x41c550u);
    }
    c->eip = 0x41f3ecu; recomp_jump(c, 0x41f3f1u); return;
}
__attribute__((noinline)) void fn_0041f3f1(X86 *RECOMP_CTX c) {
    c->eip = 0x41f3f1u; recomp_jump(c, 0x41f3f5u); return;  /* 0041f3f1 JMP 0x41f3f5 */
}
__attribute__((noinline)) void fn_0041f3f3(X86 *RECOMP_CTX c) {
    {   /* 0041f3f3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f3f3u; recomp_jump(c, 0x41f3f5u); return;
}
__attribute__((noinline)) void fn_0041f3f5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041f3f5 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0041f3f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041f3fa MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041f3fc MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0041f404 MOV dword ptr [EAX + 0xc],EDX */
    {   /* 0041f407 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f40cu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f407u; recomp_jump(c, 0x41f40cu); return;
}
__attribute__((noinline)) void fn_0041f40c(X86 *RECOMP_CTX c) {
    {   /* 0041f40c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f40d MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f411 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f418 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f41b RET 0x4 */
}
__attribute__((noinline)) void fn_0041f41e(X86 *RECOMP_CTX c) {
    {   /* 0041f41e CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f423u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41f41eu; recomp_jump(c, 0x41f423u); return;
}
__attribute__((noinline)) void fn_0041f423(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041f423 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041f427 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f428 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f42f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f432 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f440(X86 *RECOMP_CTX c) {
    {   /* 0041f440 PUSH 0x4d */
        uint32_t v_ = 0x4du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f442 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f447u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f442u; recomp_jump(c, 0x41f447u); return;
}
__attribute__((noinline)) void fn_0041f447(X86 *RECOMP_CTX c) {
    {   /* 0041f447 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f449u; recomp_jump(c, 0x41f44fu); return; }  /* 0041f449 JE 0x41f44f */
    c->eip = 0x41f449u; recomp_jump(c, 0x41f44bu); return;
}
__attribute__((noinline)) void fn_0041f44b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041f44b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f44e RET */
}
__attribute__((noinline)) void fn_0041f44f(X86 *RECOMP_CTX c) {
    {   /* 0041f44f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f451 RET */
}
__attribute__((noinline)) void fn_0041f460(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041f460 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f466 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f468 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f46d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f46e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f475 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f476 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0041f477 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0041f47b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0041f47d MOV ESI,ECX */
    {   /* 0041f47f PUSH 0x4d */
        uint32_t v_ = 0x4du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x41f481u; recomp_jump(c, 0x41f4edu); return; }  /* 0041f481 JE 0x41f4ed */
    c->eip = 0x41f481u; recomp_jump(c, 0x41f483u); return;
}
__attribute__((noinline)) void fn_0041f483(X86 *RECOMP_CTX c) {
    {   /* 0041f483 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f488u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f483u; recomp_jump(c, 0x41f488u); return;
}
__attribute__((noinline)) void fn_0041f488(X86 *RECOMP_CTX c) {
    {   /* 0041f488 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f48au; recomp_jump(c, 0x41f4a2u); return; }  /* 0041f48a JE 0x41f4a2 */
    c->eip = 0x41f48au; recomp_jump(c, 0x41f48cu); return;
}
__attribute__((noinline)) void fn_0041f48c(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041f48c MOV dword ptr [EAX + 0xc],EDI */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041f48f MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f493 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f49a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f49b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f49c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f49f RET 0x4 */
}
__attribute__((noinline)) void fn_0041f4a2(X86 *RECOMP_CTX c) {
    {   /* 0041f4a2 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f4a4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f4a9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f4a4u; recomp_jump(c, 0x41f4a9u); return;
}
__attribute__((noinline)) void fn_0041f4a9(X86 *RECOMP_CTX c) {
    {   /* 0041f4a9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041f4ac MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041f4b0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041f4b2 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41f4bau; recomp_jump(c, 0x41f4c5u); return; }  /* 0041f4ba JE 0x41f4c5 */
    c->eip = 0x41f4bau; recomp_jump(c, 0x41f4bcu); return;
}
__attribute__((noinline)) void fn_0041f4bc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f4bc MOV ECX,EAX */
    {   /* 0041f4be CALL 0x428c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f4c3u);
        recomp_call(c, 0x428c50u);
    }
    c->eip = 0x41f4beu; recomp_jump(c, 0x41f4c3u); return;
}
__attribute__((noinline)) void fn_0041f4c3(X86 *RECOMP_CTX c) {
    c->eip = 0x41f4c3u; recomp_jump(c, 0x41f4c7u); return;  /* 0041f4c3 JMP 0x41f4c7 */
}
__attribute__((noinline)) void fn_0041f4c5(X86 *RECOMP_CTX c) {
    {   /* 0041f4c5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f4c5u; recomp_jump(c, 0x41f4c7u); return;
}
__attribute__((noinline)) void fn_0041f4c7(X86 *RECOMP_CTX c) {
    {   /* 0041f4c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041f4c8 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041f4ca MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041f4d2 MOV dword ptr [EAX + 0xc],EDI */
    {   /* 0041f4d5 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f4dau);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f4d5u; recomp_jump(c, 0x41f4dau); return;
}
__attribute__((noinline)) void fn_0041f4da(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041f4da MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f4de MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f4e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f4e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f4e7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f4ea RET 0x4 */
}
__attribute__((noinline)) void fn_0041f4ed(X86 *RECOMP_CTX c) {
    {   /* 0041f4ed CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f4f2u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41f4edu; recomp_jump(c, 0x41f4f2u); return;
}
__attribute__((noinline)) void fn_0041f4f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041f4f2 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041f4f6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f4f7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f4fe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041f4ff ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f502 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f510(X86 *RECOMP_CTX c) {
    {   /* 0041f510 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f512 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041f517 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f51d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f51e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f525 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f526 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f527 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f528 PUSH 0x4e */
        uint32_t v_ = 0x4eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041f52a MOV EDI,ECX */
    {   /* 0041f52c CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f531u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f52cu; recomp_jump(c, 0x41f531u); return;
}
__attribute__((noinline)) void fn_0041f531(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041f531 MOV ESI,EAX */
    {   /* 0041f533 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41f535u; recomp_jump(c, 0x41f56au); return; }  /* 0041f535 JNE 0x41f56a */
    c->eip = 0x41f535u; recomp_jump(c, 0x41f537u); return;
}
__attribute__((noinline)) void fn_0041f537(X86 *RECOMP_CTX c) {
    {   /* 0041f537 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f539 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f53eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f539u; recomp_jump(c, 0x41f53eu); return;
}
__attribute__((noinline)) void fn_0041f53e(X86 *RECOMP_CTX c) {
    {   /* 0041f53e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041f541 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041f545 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0041f547 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x41f54bu; recomp_jump(c, 0x41f556u); return; }  /* 0041f54b JE 0x41f556 */
    c->eip = 0x41f54bu; recomp_jump(c, 0x41f54du); return;
}
__attribute__((noinline)) void fn_0041f54d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f54d MOV ECX,EAX */
    {   /* 0041f54f CALL 0x429530 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f554u);
        recomp_call(c, 0x429530u);
    }
    c->eip = 0x41f54fu; recomp_jump(c, 0x41f554u); return;
}
__attribute__((noinline)) void fn_0041f554(X86 *RECOMP_CTX c) {
    c->eip = 0x41f554u; recomp_jump(c, 0x41f558u); return;  /* 0041f554 JMP 0x41f558 */
}
__attribute__((noinline)) void fn_0041f556(X86 *RECOMP_CTX c) {
    {   /* 0041f556 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f556u; recomp_jump(c, 0x41f558u); return;
}
__attribute__((noinline)) void fn_0041f558(X86 *RECOMP_CTX c) {
    {   /* 0041f558 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041f559 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041f55b MOV dword ptr [ESP + 0x18],0xffffffff */
    c->r[6] = c->r[0];  /* 0041f563 MOV ESI,EAX */
    {   /* 0041f565 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f56au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f565u; recomp_jump(c, 0x41f56au); return;
}
__attribute__((noinline)) void fn_0041f56a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0041f56a MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0041f56e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041f56f MOV ECX,ESI */
    {   /* 0041f571 CALL 0x429600 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f576u);
        recomp_call(c, 0x429600u);
    }
    c->eip = 0x41f571u; recomp_jump(c, 0x41f576u); return;
}
__attribute__((noinline)) void fn_0041f576(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041f576 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0041f57a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f57b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f57c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f583 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f586 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f590(X86 *RECOMP_CTX c) {
    {   /* 0041f590 PUSH 0x4e */
        uint32_t v_ = 0x4eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f592 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f597u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f592u; recomp_jump(c, 0x41f597u); return;
}
__attribute__((noinline)) void fn_0041f597(X86 *RECOMP_CTX c) {
    {   /* 0041f597 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f599u; recomp_jump(c, 0x41f5a2u); return; }  /* 0041f599 JE 0x41f5a2 */
    c->eip = 0x41f599u; recomp_jump(c, 0x41f59bu); return;
}
__attribute__((noinline)) void fn_0041f59b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f59b MOV ECX,EAX */
    c->eip = 0x41f59du; recomp_jump(c, 0x429950u); return;  /* 0041f59d JMP 0x429950 */
}
__attribute__((noinline)) void fn_0041f5a2(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f5a2 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f5b0(X86 *RECOMP_CTX c) {
    {   /* 0041f5b0 PUSH 0x4e */
        uint32_t v_ = 0x4eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f5b2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f5b7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f5b2u; recomp_jump(c, 0x41f5b7u); return;
}
__attribute__((noinline)) void fn_0041f5b7(X86 *RECOMP_CTX c) {
    {   /* 0041f5b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f5b9u; recomp_jump(c, 0x41f5c2u); return; }  /* 0041f5b9 JE 0x41f5c2 */
    c->eip = 0x41f5b9u; recomp_jump(c, 0x41f5bbu); return;
}
__attribute__((noinline)) void fn_0041f5bb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f5bb MOV ECX,EAX */
    c->eip = 0x41f5bdu; recomp_jump(c, 0x429920u); return;  /* 0041f5bd JMP 0x429920 */
}
__attribute__((noinline)) void fn_0041f5c2(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f5c2 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f5d0(X86 *RECOMP_CTX c) {
    {   /* 0041f5d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f5d1 PUSH 0x4e */
        uint32_t v_ = 0x4eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f5d3 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041f5d5 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f5dau);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f5d5u; recomp_jump(c, 0x41f5dau); return;
}
__attribute__((noinline)) void fn_0041f5da(X86 *RECOMP_CTX c) {
    {   /* 0041f5da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f5dcu; recomp_jump(c, 0x41f5e6u); return; }  /* 0041f5dc JE 0x41f5e6 */
    c->eip = 0x41f5dcu; recomp_jump(c, 0x41f5deu); return;
}
__attribute__((noinline)) void fn_0041f5de(X86 *RECOMP_CTX c) {
    {   /* 0041f5de POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = c->r[0];  /* 0041f5df MOV ECX,EAX */
    c->eip = 0x41f5e1u; recomp_jump(c, 0x429670u); return;  /* 0041f5e1 JMP 0x429670 */
}
__attribute__((noinline)) void fn_0041f5e6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0041f5e6 MOV EAX,ESI */
    {   /* 0041f5e8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f5e9 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f5f0(X86 *RECOMP_CTX c) {
    {   /* 0041f5f0 PUSH 0x23 */
        uint32_t v_ = 0x23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f5f2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f5f7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f5f2u; recomp_jump(c, 0x41f5f7u); return;
}
__attribute__((noinline)) void fn_0041f5f7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f5f7 RET */
}
__attribute__((noinline)) void fn_0041f600(X86 *RECOMP_CTX c) {
    {   /* 0041f600 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f601 PUSH 0x23 */
        uint32_t v_ = 0x23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041f603 MOV ESI,ECX */
    {   /* 0041f605 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f60au);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f605u; recomp_jump(c, 0x41f60au); return;
}
__attribute__((noinline)) void fn_0041f60a(X86 *RECOMP_CTX c) {
    {   /* 0041f60a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f60cu; recomp_jump(c, 0x41f617u); return; }  /* 0041f60c JE 0x41f617 */
    c->eip = 0x41f60cu; recomp_jump(c, 0x41f60eu); return;
}
__attribute__((noinline)) void fn_0041f60e(X86 *RECOMP_CTX c) {
    {   /* 0041f60e PUSH 0x23 */
        uint32_t v_ = 0x23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041f610 MOV ECX,ESI */
    {   /* 0041f612 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f617u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41f612u; recomp_jump(c, 0x41f617u); return;
}
__attribute__((noinline)) void fn_0041f617(X86 *RECOMP_CTX c) {
    {   /* 0041f617 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f618 RET */
}
__attribute__((noinline)) void fn_0041f620(X86 *RECOMP_CTX c) {
    {   /* 0041f620 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f622 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041f627 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f62d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f62e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f635 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f636 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f637 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f638 PUSH 0x46 */
        uint32_t v_ = 0x46u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041f63a MOV EDI,ECX */
    {   /* 0041f63c CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f641u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f63cu; recomp_jump(c, 0x41f641u); return;
}
__attribute__((noinline)) void fn_0041f641(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041f641 MOV ESI,EAX */
    {   /* 0041f643 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41f645u; recomp_jump(c, 0x41f67au); return; }  /* 0041f645 JNE 0x41f67a */
    c->eip = 0x41f645u; recomp_jump(c, 0x41f647u); return;
}
__attribute__((noinline)) void fn_0041f647(X86 *RECOMP_CTX c) {
    {   /* 0041f647 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f649 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f64eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f649u; recomp_jump(c, 0x41f64eu); return;
}
__attribute__((noinline)) void fn_0041f64e(X86 *RECOMP_CTX c) {
    {   /* 0041f64e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041f651 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041f655 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0041f657 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x41f65bu; recomp_jump(c, 0x41f666u); return; }  /* 0041f65b JE 0x41f666 */
    c->eip = 0x41f65bu; recomp_jump(c, 0x41f65du); return;
}
__attribute__((noinline)) void fn_0041f65d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f65d MOV ECX,EAX */
    {   /* 0041f65f CALL 0x428a30 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f664u);
        recomp_call(c, 0x428a30u);
    }
    c->eip = 0x41f65fu; recomp_jump(c, 0x41f664u); return;
}
__attribute__((noinline)) void fn_0041f664(X86 *RECOMP_CTX c) {
    c->eip = 0x41f664u; recomp_jump(c, 0x41f668u); return;  /* 0041f664 JMP 0x41f668 */
}
__attribute__((noinline)) void fn_0041f666(X86 *RECOMP_CTX c) {
    {   /* 0041f666 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f666u; recomp_jump(c, 0x41f668u); return;
}
__attribute__((noinline)) void fn_0041f668(X86 *RECOMP_CTX c) {
    {   /* 0041f668 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041f669 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041f66b MOV dword ptr [ESP + 0x18],0xffffffff */
    c->r[6] = c->r[0];  /* 0041f673 MOV ESI,EAX */
    {   /* 0041f675 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f67au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f675u; recomp_jump(c, 0x41f67au); return;
}
__attribute__((noinline)) void fn_0041f67a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0041f67a MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0041f67e MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 0041f682 MOV DL,byte ptr [ESP + 0x24] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0041f686 MOV dword ptr [ESI + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0041f689 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[1]));  /* 0041f68d MOV dword ptr [ESI + 0x10],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041f690 MOV ECX,dword ptr [ESP + 0xc] */
    wr8((c->r[6] + 0x14u), (uint8_t)((uint8_t)c->r[2]));  /* 0041f694 MOV byte ptr [ESI + 0x14],DL */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0041f697 MOV dword ptr [ESI + 0x18],EAX */
    {   /* 0041f69a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f69b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f69c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f6a3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0041f6a6 RET 0x10 */
}
__attribute__((noinline)) void fn_0041f6b0(X86 *RECOMP_CTX c) {
    {   /* 0041f6b0 PUSH 0x51 */
        uint32_t v_ = 0x51u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f6b2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f6b7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f6b2u; recomp_jump(c, 0x41f6b7u); return;
}
__attribute__((noinline)) void fn_0041f6b7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f6b7 RET */
}
__attribute__((noinline)) void fn_0041f6c0(X86 *RECOMP_CTX c) {
    {   /* 0041f6c0 PUSH 0x4a */
        uint32_t v_ = 0x4au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f6c2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f6c7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f6c2u; recomp_jump(c, 0x41f6c7u); return;
}
__attribute__((noinline)) void fn_0041f6c7(X86 *RECOMP_CTX c) {
    {   /* 0041f6c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f6c9u; recomp_jump(c, 0x41f6cfu); return; }  /* 0041f6c9 JE 0x41f6cf */
    c->eip = 0x41f6c9u; recomp_jump(c, 0x41f6cbu); return;
}
__attribute__((noinline)) void fn_0041f6cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041f6cb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f6ce RET */
}
__attribute__((noinline)) void fn_0041f6cf(X86 *RECOMP_CTX c) {
    {   /* 0041f6cf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f6d1 RET */
}
__attribute__((noinline)) void fn_0041f6e0(X86 *RECOMP_CTX c) {
    {   /* 0041f6e0 PUSH 0x4a */
        uint32_t v_ = 0x4au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f6e2 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f6e7u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41f6e2u; recomp_jump(c, 0x41f6e7u); return;
}
__attribute__((noinline)) void fn_0041f6e7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f6e7 RET */
}
__attribute__((noinline)) void fn_0041f6f0(X86 *RECOMP_CTX c) {
    {   /* 0041f6f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f6f2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041f6f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f6fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f6fe MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f705 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f706 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f707 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f708 PUSH 0x4b */
        uint32_t v_ = 0x4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041f70a MOV EDI,ECX */
    {   /* 0041f70c CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f711u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f70cu; recomp_jump(c, 0x41f711u); return;
}
__attribute__((noinline)) void fn_0041f711(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041f711 MOV ESI,EAX */
    {   /* 0041f713 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41f715u; recomp_jump(c, 0x41f74au); return; }  /* 0041f715 JNE 0x41f74a */
    c->eip = 0x41f715u; recomp_jump(c, 0x41f717u); return;
}
__attribute__((noinline)) void fn_0041f717(X86 *RECOMP_CTX c) {
    {   /* 0041f717 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f719 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f71eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f719u; recomp_jump(c, 0x41f71eu); return;
}
__attribute__((noinline)) void fn_0041f71e(X86 *RECOMP_CTX c) {
    {   /* 0041f71e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041f721 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041f725 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0041f727 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x41f72bu; recomp_jump(c, 0x41f736u); return; }  /* 0041f72b JE 0x41f736 */
    c->eip = 0x41f72bu; recomp_jump(c, 0x41f72du); return;
}
__attribute__((noinline)) void fn_0041f72d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f72d MOV ECX,EAX */
    {   /* 0041f72f CALL 0x428cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f734u);
        recomp_call(c, 0x428cd0u);
    }
    c->eip = 0x41f72fu; recomp_jump(c, 0x41f734u); return;
}
__attribute__((noinline)) void fn_0041f734(X86 *RECOMP_CTX c) {
    c->eip = 0x41f734u; recomp_jump(c, 0x41f738u); return;  /* 0041f734 JMP 0x41f738 */
}
__attribute__((noinline)) void fn_0041f736(X86 *RECOMP_CTX c) {
    {   /* 0041f736 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f736u; recomp_jump(c, 0x41f738u); return;
}
__attribute__((noinline)) void fn_0041f738(X86 *RECOMP_CTX c) {
    {   /* 0041f738 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041f739 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041f73b MOV dword ptr [ESP + 0x18],0xffffffff */
    c->r[6] = c->r[0];  /* 0041f743 MOV ESI,EAX */
    {   /* 0041f745 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f74au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f745u; recomp_jump(c, 0x41f74au); return;
}
__attribute__((noinline)) void fn_0041f74a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0041f74a MOV EAX,dword ptr [0xad7800] */
    {   /* 0041f74f CMP byte ptr [EAX + 0x80],0x24 */
        uint32_t ad_ = (c->r[0] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x41f756u; recomp_jump(c, 0x41f7a3u); return; }  /* 0041f756 JB 0x41f7a3 */
    c->eip = 0x41f756u; recomp_jump(c, 0x41f758u); return;
}
__attribute__((noinline)) void fn_0041f758(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0041f758 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0041f75b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f75du; recomp_jump(c, 0x41f789u); return; }  /* 0041f75d JE 0x41f789 */
    c->eip = 0x41f75du; recomp_jump(c, 0x41f75fu); return;
}
__attribute__((noinline)) void fn_0041f75f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8f14u);  /* 0041f75f MOV ECX,dword ptr [0xad8f14] */
    c->r[2] = rd32(c->r[1]);  /* 0041f765 MOV EDX,dword ptr [ECX] */
    {   /* 0041f767 PUSH 0x9f0d08 */
        uint32_t v_ = 0x9f0d08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f76c CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x41f76fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41f76cu; recomp_jump(c, 0x41f76fu); return;
}
__attribute__((noinline)) void fn_0041f76f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0041f76f MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0041f773 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0041f774 MOV dword ptr [ESI + 0x10],EAX */
    {   /* 0041f777 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f778 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f77c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f783 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f786 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f789(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0041f789 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0041f78d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[1]));  /* 0041f78e MOV dword ptr [ESI + 0x10],ECX */
    {   /* 0041f791 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f792 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f796 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f79d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f7a0 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f7a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0041f7a3 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041f7a7 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[2]));  /* 0041f7ab MOV dword ptr [ESI + 0x10],EDX */
    {   /* 0041f7ae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f7af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f7b0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f7b7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f7ba RET 0x4 */
}
__attribute__((noinline)) void fn_0041f7c0(X86 *RECOMP_CTX c) {
    {   /* 0041f7c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f7c2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041f7c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f7cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f7ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f7d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f7d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f7d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f7d8 PUSH 0x4b */
        uint32_t v_ = 0x4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041f7da MOV EDI,ECX */
    {   /* 0041f7dc CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f7e1u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f7dcu; recomp_jump(c, 0x41f7e1u); return;
}
__attribute__((noinline)) void fn_0041f7e1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041f7e1 MOV ESI,EAX */
    {   /* 0041f7e3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41f7e5u; recomp_jump(c, 0x41f81au); return; }  /* 0041f7e5 JNE 0x41f81a */
    c->eip = 0x41f7e5u; recomp_jump(c, 0x41f7e7u); return;
}
__attribute__((noinline)) void fn_0041f7e7(X86 *RECOMP_CTX c) {
    {   /* 0041f7e7 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f7e9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f7eeu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f7e9u; recomp_jump(c, 0x41f7eeu); return;
}
__attribute__((noinline)) void fn_0041f7ee(X86 *RECOMP_CTX c) {
    {   /* 0041f7ee ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041f7f1 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041f7f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0041f7f7 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x41f7fbu; recomp_jump(c, 0x41f806u); return; }  /* 0041f7fb JE 0x41f806 */
    c->eip = 0x41f7fbu; recomp_jump(c, 0x41f7fdu); return;
}
__attribute__((noinline)) void fn_0041f7fd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f7fd MOV ECX,EAX */
    {   /* 0041f7ff CALL 0x428cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f804u);
        recomp_call(c, 0x428cd0u);
    }
    c->eip = 0x41f7ffu; recomp_jump(c, 0x41f804u); return;
}
__attribute__((noinline)) void fn_0041f804(X86 *RECOMP_CTX c) {
    c->eip = 0x41f804u; recomp_jump(c, 0x41f808u); return;  /* 0041f804 JMP 0x41f808 */
}
__attribute__((noinline)) void fn_0041f806(X86 *RECOMP_CTX c) {
    {   /* 0041f806 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f806u; recomp_jump(c, 0x41f808u); return;
}
__attribute__((noinline)) void fn_0041f808(X86 *RECOMP_CTX c) {
    {   /* 0041f808 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041f809 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041f80b MOV dword ptr [ESP + 0x18],0xffffffff */
    c->r[6] = c->r[0];  /* 0041f813 MOV ESI,EAX */
    {   /* 0041f815 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f81au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f815u; recomp_jump(c, 0x41f81au); return;
}
__attribute__((noinline)) void fn_0041f81a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0041f81a MOV EAX,dword ptr [0xad7800] */
    {   /* 0041f81f CMP byte ptr [EAX + 0x80],0x24 */
        uint32_t ad_ = (c->r[0] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x41f826u; recomp_jump(c, 0x41f873u); return; }  /* 0041f826 JB 0x41f873 */
    c->eip = 0x41f826u; recomp_jump(c, 0x41f828u); return;
}
__attribute__((noinline)) void fn_0041f828(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0041f828 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0041f82b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f82du; recomp_jump(c, 0x41f859u); return; }  /* 0041f82d JE 0x41f859 */
    c->eip = 0x41f82du; recomp_jump(c, 0x41f82fu); return;
}
__attribute__((noinline)) void fn_0041f82f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8f14u);  /* 0041f82f MOV ECX,dword ptr [0xad8f14] */
    c->r[2] = rd32(c->r[1]);  /* 0041f835 MOV EDX,dword ptr [ECX] */
    {   /* 0041f837 PUSH 0x9f0d58 */
        uint32_t v_ = 0x9f0d58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f83c CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x41f83fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41f83cu; recomp_jump(c, 0x41f83fu); return;
}
__attribute__((noinline)) void fn_0041f83f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0041f83f MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0041f843 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0041f844 MOV dword ptr [ESI + 0x14],EAX */
    {   /* 0041f847 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f848 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f84c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f853 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f856 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f859(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0041f859 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0041f85d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[1]));  /* 0041f85e MOV dword ptr [ESI + 0x14],ECX */
    {   /* 0041f861 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f862 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f866 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f86d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f870 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f873(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0041f873 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041f877 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[2]));  /* 0041f87b MOV dword ptr [ESI + 0x14],EDX */
    {   /* 0041f87e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f87f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f880 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f887 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f88a RET 0x4 */
}
__attribute__((noinline)) void fn_0041f890(X86 *RECOMP_CTX c) {
    {   /* 0041f890 PUSH 0x4b */
        uint32_t v_ = 0x4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f892 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f897u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f892u; recomp_jump(c, 0x41f897u); return;
}
__attribute__((noinline)) void fn_0041f897(X86 *RECOMP_CTX c) {
    {   /* 0041f897 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f899u; recomp_jump(c, 0x41f89fu); return; }  /* 0041f899 JE 0x41f89f */
    c->eip = 0x41f899u; recomp_jump(c, 0x41f89bu); return;
}
__attribute__((noinline)) void fn_0041f89b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0041f89b MOV EAX,dword ptr [EAX + 0x14] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f89e RET */
}
__attribute__((noinline)) void fn_0041f89f(X86 *RECOMP_CTX c) {
    {   /* 0041f89f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f8a1 RET */
}
__attribute__((noinline)) void fn_0041f8b0(X86 *RECOMP_CTX c) {
    {   /* 0041f8b0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f8b2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041f8b7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041f8bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041f8be MOV dword ptr FS:[0x0],ESP */
    {   /* 0041f8c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f8c6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f8c7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f8c8 PUSH 0x4b */
        uint32_t v_ = 0x4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041f8ca MOV EDI,ECX */
    {   /* 0041f8cc CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f8d1u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f8ccu; recomp_jump(c, 0x41f8d1u); return;
}
__attribute__((noinline)) void fn_0041f8d1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041f8d1 MOV ESI,EAX */
    {   /* 0041f8d3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41f8d5u; recomp_jump(c, 0x41f90au); return; }  /* 0041f8d5 JNE 0x41f90a */
    c->eip = 0x41f8d5u; recomp_jump(c, 0x41f8d7u); return;
}
__attribute__((noinline)) void fn_0041f8d7(X86 *RECOMP_CTX c) {
    {   /* 0041f8d7 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f8d9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f8deu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41f8d9u; recomp_jump(c, 0x41f8deu); return;
}
__attribute__((noinline)) void fn_0041f8de(X86 *RECOMP_CTX c) {
    {   /* 0041f8de ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0041f8e1 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0041f8e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0041f8e7 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x41f8ebu; recomp_jump(c, 0x41f8f6u); return; }  /* 0041f8eb JE 0x41f8f6 */
    c->eip = 0x41f8ebu; recomp_jump(c, 0x41f8edu); return;
}
__attribute__((noinline)) void fn_0041f8ed(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041f8ed MOV ECX,EAX */
    {   /* 0041f8ef CALL 0x428cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f8f4u);
        recomp_call(c, 0x428cd0u);
    }
    c->eip = 0x41f8efu; recomp_jump(c, 0x41f8f4u); return;
}
__attribute__((noinline)) void fn_0041f8f4(X86 *RECOMP_CTX c) {
    c->eip = 0x41f8f4u; recomp_jump(c, 0x41f8f8u); return;  /* 0041f8f4 JMP 0x41f8f8 */
}
__attribute__((noinline)) void fn_0041f8f6(X86 *RECOMP_CTX c) {
    {   /* 0041f8f6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41f8f6u; recomp_jump(c, 0x41f8f8u); return;
}
__attribute__((noinline)) void fn_0041f8f8(X86 *RECOMP_CTX c) {
    {   /* 0041f8f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041f8f9 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0041f8fb MOV dword ptr [ESP + 0x18],0xffffffff */
    c->r[6] = c->r[0];  /* 0041f903 MOV ESI,EAX */
    {   /* 0041f905 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f90au);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41f905u; recomp_jump(c, 0x41f90au); return;
}
__attribute__((noinline)) void fn_0041f90a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0041f90a MOV EAX,dword ptr [0xad7800] */
    {   /* 0041f90f CMP byte ptr [EAX + 0x80],0x24 */
        uint32_t ad_ = (c->r[0] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x41f916u; recomp_jump(c, 0x41f963u); return; }  /* 0041f916 JB 0x41f963 */
    c->eip = 0x41f916u; recomp_jump(c, 0x41f918u); return;
}
__attribute__((noinline)) void fn_0041f918(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0041f918 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0041f91b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f91du; recomp_jump(c, 0x41f949u); return; }  /* 0041f91d JE 0x41f949 */
    c->eip = 0x41f91du; recomp_jump(c, 0x41f91fu); return;
}
__attribute__((noinline)) void fn_0041f91f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8f14u);  /* 0041f91f MOV ECX,dword ptr [0xad8f14] */
    c->r[2] = rd32(c->r[1]);  /* 0041f925 MOV EDX,dword ptr [ECX] */
    {   /* 0041f927 PUSH 0x9f0db8 */
        uint32_t v_ = 0x9f0db8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f92c CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x41f92fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41f92cu; recomp_jump(c, 0x41f92fu); return;
}
__attribute__((noinline)) void fn_0041f92f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0041f92f MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0041f933 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0041f934 MOV dword ptr [ESI + 0x18],EAX */
    {   /* 0041f937 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f938 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f93c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f943 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f946 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f949(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0041f949 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0041f94d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[1]));  /* 0041f94e MOV dword ptr [ESI + 0x18],ECX */
    {   /* 0041f951 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041f952 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f956 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f95d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f960 RET 0x4 */
}
__attribute__((noinline)) void fn_0041f963(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0041f963 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041f967 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[2]));  /* 0041f96b MOV dword ptr [ESI + 0x18],EDX */
    {   /* 0041f96e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041f96f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041f970 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041f977 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041f97a RET 0x4 */
}
__attribute__((noinline)) void fn_0041f980(X86 *RECOMP_CTX c) {
    {   /* 0041f980 PUSH 0x4b */
        uint32_t v_ = 0x4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f982 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f987u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f982u; recomp_jump(c, 0x41f987u); return;
}
__attribute__((noinline)) void fn_0041f987(X86 *RECOMP_CTX c) {
    {   /* 0041f987 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f989u; recomp_jump(c, 0x41f98fu); return; }  /* 0041f989 JE 0x41f98f */
    c->eip = 0x41f989u; recomp_jump(c, 0x41f98bu); return;
}
__attribute__((noinline)) void fn_0041f98b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x18u));  /* 0041f98b MOV EAX,dword ptr [EAX + 0x18] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f98e RET */
}
__attribute__((noinline)) void fn_0041f98f(X86 *RECOMP_CTX c) {
    {   /* 0041f98f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f991 RET */
}
__attribute__((noinline)) void fn_0041f9a0(X86 *RECOMP_CTX c) {
    {   /* 0041f9a0 PUSH 0x4b */
        uint32_t v_ = 0x4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f9a2 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f9a7u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41f9a2u; recomp_jump(c, 0x41f9a7u); return;
}
__attribute__((noinline)) void fn_0041f9a7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f9a7 RET */
}
__attribute__((noinline)) void fn_0041f9b0(X86 *RECOMP_CTX c) {
    {   /* 0041f9b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f9b1 PUSH 0x4b */
        uint32_t v_ = 0x4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f9b3 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f9b8u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41f9b3u; recomp_jump(c, 0x41f9b8u); return;
}
__attribute__((noinline)) void fn_0041f9b8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0041f9b8 MOV ESI,EAX */
    {   /* 0041f9ba TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f9bcu; recomp_jump(c, 0x41f9f2u); return; }  /* 0041f9bc JE 0x41f9f2 */
    c->eip = 0x41f9bcu; recomp_jump(c, 0x41f9beu); return;
}
__attribute__((noinline)) void fn_0041f9be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0041f9be MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0041f9c1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41f9c3u; recomp_jump(c, 0x41f9f2u); return; }  /* 0041f9c3 JE 0x41f9f2 */
    c->eip = 0x41f9c3u; recomp_jump(c, 0x41f9c5u); return;
}
__attribute__((noinline)) void fn_0041f9c5(X86 *RECOMP_CTX c) {
    {   /* 0041f9c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0041f9c6 MOV ECX,0xaae940 */
    {   /* 0041f9cb CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f9d0u);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x41f9cbu; recomp_jump(c, 0x41f9d0u); return;
}
__attribute__((noinline)) void fn_0041f9d0(X86 *RECOMP_CTX c) {
    {   /* 0041f9d0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041f9d2 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0041f9d4 MOV ECX,0xaae940 */
    {   /* 0041f9d9 CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41f9deu);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x41f9d9u; recomp_jump(c, 0x41f9deu); return;
}
__attribute__((noinline)) void fn_0041f9de(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0041f9de MOV dword ptr [ESI + 0x14],EAX */
    wr16(c->r[0], (uint16_t)(0x4u));  /* 0041f9e1 MOV word ptr [EAX],0x4 */
    wr16((c->r[0] + 0x2u), (uint16_t)(0x0u));  /* 0041f9e6 MOV word ptr [EAX + 0x2],0x0 */
    wr16((c->r[0] + 0x4u), (uint16_t)(0x0u));  /* 0041f9ec MOV word ptr [EAX + 0x4],0x0 */
    c->eip = 0x41f9ecu; recomp_jump(c, 0x41f9f2u); return;
}
__attribute__((noinline)) void fn_0041f9f2(X86 *RECOMP_CTX c) {
    {   /* 0041f9f2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041f9f3 RET */
}
__attribute__((noinline)) void fn_0041fa00(X86 *RECOMP_CTX c) {
    {   /* 0041fa00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041fa01 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0041fa03 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0041fa07 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41fa09u; recomp_jump(c, 0x41fa17u); return; }  /* 0041fa09 JE 0x41fa17 */
    c->eip = 0x41fa09u; recomp_jump(c, 0x41fa0bu); return;
}
__attribute__((noinline)) void fn_0041fa0b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0041fa0b MOV EAX,dword ptr [ECX] */
    {   /* 0041fa0d CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x41fa13u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41fa0du; recomp_jump(c, 0x41fa13u); return;
}
__attribute__((noinline)) void fn_0041fa13(X86 *RECOMP_CTX c) {
    {   /* 0041fa13 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41fa15u; recomp_jump(c, 0x41fa80u); return; }  /* 0041fa15 JNE 0x41fa80 */
    c->eip = 0x41fa15u; recomp_jump(c, 0x41fa17u); return;
}
__attribute__((noinline)) void fn_0041fa17(X86 *RECOMP_CTX c) {
    {   /* 0041fa17 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0041fa18 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0041fa1c TEST EDI,0x100000 */
        uint32_t r_ = (c->r[7] & 0x100000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41fa22u; recomp_jump(c, 0x41fa3fu); return; }  /* 0041fa22 JE 0x41fa3f */
    c->eip = 0x41fa22u; recomp_jump(c, 0x41fa24u); return;
}
__attribute__((noinline)) void fn_0041fa24(X86 *RECOMP_CTX c) {
    {   /* 0041fa24 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041fa26 MOV ECX,ESI */
    {   /* 0041fa28 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fa2du);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41fa28u; recomp_jump(c, 0x41fa2du); return;
}
__attribute__((noinline)) void fn_0041fa2d(X86 *RECOMP_CTX c) {
    {   /* 0041fa2d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41fa2fu; recomp_jump(c, 0x41fa36u); return; }  /* 0041fa2f JE 0x41fa36 */
    c->eip = 0x41fa2fu; recomp_jump(c, 0x41fa31u); return;
}
__attribute__((noinline)) void fn_0041fa31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041fa31 MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x41fa34u; recomp_jump(c, 0x41fa38u); return;  /* 0041fa34 JMP 0x41fa38 */
}
__attribute__((noinline)) void fn_0041fa36(X86 *RECOMP_CTX c) {
    {   /* 0041fa36 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41fa36u; recomp_jump(c, 0x41fa38u); return;
}
__attribute__((noinline)) void fn_0041fa38(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0041fa38 MOV ECX,EAX */
    {   /* 0041fa3a CALL 0x42a1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fa3fu);
        recomp_call(c, 0x42a1b0u);
    }
    c->eip = 0x41fa3au; recomp_jump(c, 0x41fa3fu); return;
}
__attribute__((noinline)) void fn_0041fa3f(X86 *RECOMP_CTX c) {
    {   /* 0041fa3f TEST EDI,0x200000 */
        uint32_t r_ = (c->r[7] & 0x200000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041fa45 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x41fa46u; recomp_jump(c, 0x41fa80u); return; }  /* 0041fa46 JE 0x41fa80 */
    c->eip = 0x41fa46u; recomp_jump(c, 0x41fa48u); return;
}
__attribute__((noinline)) void fn_0041fa48(X86 *RECOMP_CTX c) {
    {   /* 0041fa48 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fa4a PUSH 0xab002c */
        uint32_t v_ = 0xab002cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fa4f PUSH 0xaafe68 */
        uint32_t v_ = 0xaafe68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fa54 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fa56 PUSH 0x3a */
        uint32_t v_ = 0x3au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041fa58 MOV ECX,ESI */
    {   /* 0041fa5a CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fa5fu);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41fa5au; recomp_jump(c, 0x41fa5fu); return;
}
__attribute__((noinline)) void fn_0041fa5f(X86 *RECOMP_CTX c) {
    {   /* 0041fa5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fa60 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x41fa65u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x41fa60u; recomp_jump(c, 0x41fa65u); return;
}
__attribute__((noinline)) void fn_0041fa65(X86 *RECOMP_CTX c) {
    {   /* 0041fa65 ADD ESP,0x14 */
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
    {   /* 0041fa68 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41fa6au; recomp_jump(c, 0x41fa80u); return; }  /* 0041fa6a JE 0x41fa80 */
    c->eip = 0x41fa6au; recomp_jump(c, 0x41fa6cu); return;
}
__attribute__((noinline)) void fn_0041fa6c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0041fa6c MOV EDX,dword ptr [EAX + 0xc] */
    c->r[1] = (c->r[0] + 0xcu);  /* 0041fa6f LEA ECX,dword ptr [EAX + 0xc] */
    {   /* 0041fa72 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fa74 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x41fa77u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41fa74u; recomp_jump(c, 0x41fa77u); return;
}
__attribute__((noinline)) void fn_0041fa77(X86 *RECOMP_CTX c) {
    {   /* 0041fa77 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fa78 CALL 0x677c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fa7du);
        recomp_call(c, 0x677c00u);
    }
    c->eip = 0x41fa78u; recomp_jump(c, 0x41fa7du); return;
}
__attribute__((noinline)) void fn_0041fa7d(X86 *RECOMP_CTX c) {
    {   /* 0041fa7d ADD ESP,0x8 */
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
    c->eip = 0x41fa7du; recomp_jump(c, 0x41fa80u); return;
}
__attribute__((noinline)) void fn_0041fa80(X86 *RECOMP_CTX c) {
    {   /* 0041fa80 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0041fa81 RET 0xc */
}
__attribute__((noinline)) void fn_0041fa90(X86 *RECOMP_CTX c) {
    {   /* 0041fa90 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fa92 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041fa97 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041fa9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041fa9e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041faa5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041faa6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041faa7 PUSH 0x55 */
        uint32_t v_ = 0x55u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041faa9 MOV ESI,ECX */
    {   /* 0041faab CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fab0u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41faabu; recomp_jump(c, 0x41fab0u); return;
}
__attribute__((noinline)) void fn_0041fab0(X86 *RECOMP_CTX c) {
    {   /* 0041fab0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41fab2u; recomp_jump(c, 0x41fb00u); return; }  /* 0041fab2 JNE 0x41fb00 */
    c->eip = 0x41fab2u; recomp_jump(c, 0x41fab4u); return;
}
__attribute__((noinline)) void fn_0041fab4(X86 *RECOMP_CTX c) {
    {   /* 0041fab4 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fab6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fabbu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41fab6u; recomp_jump(c, 0x41fabbu); return;
}
__attribute__((noinline)) void fn_0041fabb(X86 *RECOMP_CTX c) {
    {   /* 0041fabb ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041fabe MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041fac2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041fac4 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41faccu; recomp_jump(c, 0x41fadcu); return; }  /* 0041facc JE 0x41fadc */
    c->eip = 0x41faccu; recomp_jump(c, 0x41faceu); return;
}
__attribute__((noinline)) void fn_0041face(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041face MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0041fad2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041fad3 MOV ECX,EAX */
    {   /* 0041fad5 CALL 0x4282d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fadau);
        recomp_call(c, 0x4282d0u);
    }
    c->eip = 0x41fad5u; recomp_jump(c, 0x41fadau); return;
}
__attribute__((noinline)) void fn_0041fada(X86 *RECOMP_CTX c) {
    c->eip = 0x41fadau; recomp_jump(c, 0x41fadeu); return;  /* 0041fada JMP 0x41fade */
}
__attribute__((noinline)) void fn_0041fadc(X86 *RECOMP_CTX c) {
    {   /* 0041fadc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41fadcu; recomp_jump(c, 0x41fadeu); return;
}
__attribute__((noinline)) void fn_0041fade(X86 *RECOMP_CTX c) {
    {   /* 0041fade PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041fadf MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041fae1 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041fae9 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41faeeu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41fae9u; recomp_jump(c, 0x41faeeu); return;
}
__attribute__((noinline)) void fn_0041faee(X86 *RECOMP_CTX c) {
    {   /* 0041faee POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041faef MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041faf3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041fafa ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041fafd RET 0x4 */
}
__attribute__((noinline)) void fn_0041fb00(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0041fb00 MOV DL,byte ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041fb04 MOV ECX,dword ptr [ESP + 0x8] */
    wr8((c->r[0] + 0xcu), (uint8_t)((uint8_t)c->r[2]));  /* 0041fb08 MOV byte ptr [EAX + 0xc],DL */
    {   /* 0041fb0b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041fb0c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041fb13 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041fb16 RET 0x4 */
}
__attribute__((noinline)) void fn_0041fb20(X86 *RECOMP_CTX c) {
    {   /* 0041fb20 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fb21 PUSH 0x55 */
        uint32_t v_ = 0x55u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fb23 OR BL,0xff */
        uint32_t r_ = ((uint8_t)c->r[3] | 0xffu) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041fb26 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fb2bu);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41fb26u; recomp_jump(c, 0x41fb2bu); return;
}
__attribute__((noinline)) void fn_0041fb2b(X86 *RECOMP_CTX c) {
    {   /* 0041fb2b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41fb2du; recomp_jump(c, 0x41fb34u); return; }  /* 0041fb2d JE 0x41fb34 */
    c->eip = 0x41fb2du; recomp_jump(c, 0x41fb2fu); return;
}
__attribute__((noinline)) void fn_0041fb2f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xcu))) & 0xffu);  /* 0041fb2f MOV AL,byte ptr [EAX + 0xc] */
    {   /* 0041fb32 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041fb33 RET */
}
__attribute__((noinline)) void fn_0041fb34(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0041fb34 MOV AL,BL */
    {   /* 0041fb36 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041fb37 RET */
}
__attribute__((noinline)) void fn_0041fb40(X86 *RECOMP_CTX c) {
    {   /* 0041fb40 PUSH 0x55 */
        uint32_t v_ = 0x55u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fb42 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fb47u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41fb42u; recomp_jump(c, 0x41fb47u); return;
}
__attribute__((noinline)) void fn_0041fb47(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041fb47 RET */
}
__attribute__((noinline)) void fn_0041fb50(X86 *RECOMP_CTX c) {
    {   /* 0041fb50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fb52 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041fb57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041fb5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041fb5e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041fb65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fb66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fb67 PUSH 0x59 */
        uint32_t v_ = 0x59u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041fb69 MOV ESI,ECX */
    {   /* 0041fb6b CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fb70u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41fb6bu; recomp_jump(c, 0x41fb70u); return;
}
__attribute__((noinline)) void fn_0041fb70(X86 *RECOMP_CTX c) {
    {   /* 0041fb70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41fb72u; recomp_jump(c, 0x41fbc0u); return; }  /* 0041fb72 JNE 0x41fbc0 */
    c->eip = 0x41fb72u; recomp_jump(c, 0x41fb74u); return;
}
__attribute__((noinline)) void fn_0041fb74(X86 *RECOMP_CTX c) {
    {   /* 0041fb74 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fb76 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fb7bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41fb76u; recomp_jump(c, 0x41fb7bu); return;
}
__attribute__((noinline)) void fn_0041fb7b(X86 *RECOMP_CTX c) {
    {   /* 0041fb7b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041fb7e MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041fb82 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041fb84 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41fb8cu; recomp_jump(c, 0x41fb9cu); return; }  /* 0041fb8c JE 0x41fb9c */
    c->eip = 0x41fb8cu; recomp_jump(c, 0x41fb8eu); return;
}
__attribute__((noinline)) void fn_0041fb8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041fb8e MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0041fb92 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041fb93 MOV ECX,EAX */
    {   /* 0041fb95 CALL 0x4282f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fb9au);
        recomp_call(c, 0x4282f0u);
    }
    c->eip = 0x41fb95u; recomp_jump(c, 0x41fb9au); return;
}
__attribute__((noinline)) void fn_0041fb9a(X86 *RECOMP_CTX c) {
    c->eip = 0x41fb9au; recomp_jump(c, 0x41fb9eu); return;  /* 0041fb9a JMP 0x41fb9e */
}
__attribute__((noinline)) void fn_0041fb9c(X86 *RECOMP_CTX c) {
    {   /* 0041fb9c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41fb9cu; recomp_jump(c, 0x41fb9eu); return;
}
__attribute__((noinline)) void fn_0041fb9e(X86 *RECOMP_CTX c) {
    {   /* 0041fb9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041fb9f MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041fba1 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041fba9 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fbaeu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41fba9u; recomp_jump(c, 0x41fbaeu); return;
}
__attribute__((noinline)) void fn_0041fbae(X86 *RECOMP_CTX c) {
    {   /* 0041fbae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041fbaf MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041fbb3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041fbba ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041fbbd RET 0x4 */
}
__attribute__((noinline)) void fn_0041fbc0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041fbc0 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041fbc4 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0041fbc8 MOV dword ptr [EAX + 0xc],EDX */
    {   /* 0041fbcb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041fbcc MOV dword ptr FS:[0x0],ECX */
    {   /* 0041fbd3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041fbd6 RET 0x4 */
}
__attribute__((noinline)) void fn_0041fbe0(X86 *RECOMP_CTX c) {
    {   /* 0041fbe0 PUSH 0x59 */
        uint32_t v_ = 0x59u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fbe2 CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fbe7u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x41fbe2u; recomp_jump(c, 0x41fbe7u); return;
}
__attribute__((noinline)) void fn_0041fbe7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041fbe7 RET */
}
__attribute__((noinline)) void fn_0041fbf0(X86 *RECOMP_CTX c) {
    {   /* 0041fbf0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fbf2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0041fbf7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041fbfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041fbfe MOV dword ptr FS:[0x0],ESP */
    {   /* 0041fc05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fc06 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fc07 PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041fc09 MOV ESI,ECX */
    {   /* 0041fc0b CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fc10u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41fc0bu; recomp_jump(c, 0x41fc10u); return;
}
__attribute__((noinline)) void fn_0041fc10(X86 *RECOMP_CTX c) {
    {   /* 0041fc10 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41fc12u; recomp_jump(c, 0x41fc60u); return; }  /* 0041fc12 JNE 0x41fc60 */
    c->eip = 0x41fc12u; recomp_jump(c, 0x41fc14u); return;
}
__attribute__((noinline)) void fn_0041fc14(X86 *RECOMP_CTX c) {
    {   /* 0041fc14 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fc16 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fc1bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41fc16u; recomp_jump(c, 0x41fc1bu); return;
}
__attribute__((noinline)) void fn_0041fc1b(X86 *RECOMP_CTX c) {
    {   /* 0041fc1b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0041fc1e MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0041fc22 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041fc24 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41fc2cu; recomp_jump(c, 0x41fc3cu); return; }  /* 0041fc2c JE 0x41fc3c */
    c->eip = 0x41fc2cu; recomp_jump(c, 0x41fc2eu); return;
}
__attribute__((noinline)) void fn_0041fc2e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0041fc2e MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0041fc32 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041fc33 MOV ECX,EAX */
    {   /* 0041fc35 CALL 0x428e30 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fc3au);
        recomp_call(c, 0x428e30u);
    }
    c->eip = 0x41fc35u; recomp_jump(c, 0x41fc3au); return;
}
__attribute__((noinline)) void fn_0041fc3a(X86 *RECOMP_CTX c) {
    c->eip = 0x41fc3au; recomp_jump(c, 0x41fc3eu); return;  /* 0041fc3a JMP 0x41fc3e */
}
__attribute__((noinline)) void fn_0041fc3c(X86 *RECOMP_CTX c) {
    {   /* 0041fc3c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41fc3cu; recomp_jump(c, 0x41fc3eu); return;
}
__attribute__((noinline)) void fn_0041fc3e(X86 *RECOMP_CTX c) {
    {   /* 0041fc3e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041fc3f MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041fc41 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041fc49 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fc4eu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41fc49u; recomp_jump(c, 0x41fc4eu); return;
}
__attribute__((noinline)) void fn_0041fc4e(X86 *RECOMP_CTX c) {
    {   /* 0041fc4e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0041fc4f MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041fc53 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041fc5a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041fc5d RET 0x4 */
}
__attribute__((noinline)) void fn_0041fc60(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0041fc60 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041fc64 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0041fc68 MOV dword ptr [EAX + 0xc],EDX */
    {   /* 0041fc6b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041fc6c MOV dword ptr FS:[0x0],ECX */
    {   /* 0041fc73 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041fc76 RET 0x4 */
}
__attribute__((noinline)) void fn_0041fc80(X86 *RECOMP_CTX c) {
    {   /* 0041fc80 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fc81 PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 0041fc83 MOV dword ptr [ESP + 0x4],0x0 */
    {   /* 0041fc8b CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fc90u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41fc8bu; recomp_jump(c, 0x41fc90u); return;
}
__attribute__((noinline)) void fn_0041fc90(X86 *RECOMP_CTX c) {
    {   /* 0041fc90 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41fc92u; recomp_jump(c, 0x41fc99u); return; }  /* 0041fc92 JE 0x41fc99 */
    c->eip = 0x41fc92u; recomp_jump(c, 0x41fc94u); return;
}
__attribute__((noinline)) void fn_0041fc94(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0041fc94 FLD float ptr [EAX + 0xc] */
    {   /* 0041fc97 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041fc98 RET */
}
__attribute__((noinline)) void fn_0041fc99(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 0041fc99 FLD float ptr [ESP] */
    {   /* 0041fc9c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041fc9d RET */
}
__attribute__((noinline)) void fn_0041fca0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x3cu));  /* 0041fca0 MOV EAX,dword ptr [ECX + 0x3c] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041fca3 RET */
}
__attribute__((noinline)) void fn_0041fcb0(X86 *RECOMP_CTX c) {
    {   /* 0041fcb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0041fcb1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0041fcb5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041fcb7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041fcb8 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x41fcbau; recomp_jump(c, 0x41fd67u); return; }  /* 0041fcba JE 0x41fd67 */
    c->eip = 0x41fcbau; recomp_jump(c, 0x41fcc0u); return;
}
__attribute__((noinline)) void fn_0041fcc0(X86 *RECOMP_CTX c) {
    {   /* 0041fcc0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fcc1 PUSH 0x9f0be8 */
        uint32_t v_ = 0x9f0be8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 0041fcc6 MOV ECX,0xad5b00 */
    {   /* 0041fccb CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fcd0u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x41fccbu; recomp_jump(c, 0x41fcd0u); return;
}
__attribute__((noinline)) void fn_0041fcd0(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd8((c->r[6] + 0x4u)));  /* 0041fcd0 MOVZX EBX,byte ptr [ESI + 0x4] */
    {   /* 0041fcd4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041fcd5 MOV ECX,EDI */
    {   /* 0041fcd7 CALL 0x41cdf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fcdcu);
        recomp_call(c, 0x41cdf0u);
    }
    c->eip = 0x41fcd7u; recomp_jump(c, 0x41fcdcu); return;
}
__attribute__((noinline)) void fn_0041fcdc(X86 *RECOMP_CTX c) {
    {   /* 0041fcdc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41fcdeu; recomp_jump(c, 0x41fce8u); return; }  /* 0041fcde JE 0x41fce8 */
    c->eip = 0x41fcdeu; recomp_jump(c, 0x41fce0u); return;
}
__attribute__((noinline)) void fn_0041fce0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0041fce0 MOV ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0041fce3 MOV dword ptr [EAX + 0x8],ECX */
    c->eip = 0x41fce6u; recomp_jump(c, 0x41fceeu); return;  /* 0041fce6 JMP 0x41fcee */
}
__attribute__((noinline)) void fn_0041fce8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0041fce8 MOV EDX,dword ptr [ESI + 0x8] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[2]));  /* 0041fceb MOV dword ptr [EDI + 0x4],EDX */
    c->eip = 0x41fcebu; recomp_jump(c, 0x41fceeu); return;
}
__attribute__((noinline)) void fn_0041fcee(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0041fcee MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0041fcf2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41fcf4u; recomp_jump(c, 0x41fd00u); return; }  /* 0041fcf4 JE 0x41fd00 */
    c->eip = 0x41fcf4u; recomp_jump(c, 0x41fcf6u); return;
}
__attribute__((noinline)) void fn_0041fcf6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0041fcf6 MOV EAX,dword ptr [ESI] */
    {   /* 0041fcf8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041fcfa MOV ECX,ESI */
    {   /* 0041fcfc CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x41fcfeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41fcfcu; recomp_jump(c, 0x41fcfeu); return;
}
__attribute__((noinline)) void fn_0041fcfe(X86 *RECOMP_CTX c) {
    c->eip = 0x41fcfeu; recomp_jump(c, 0x41fd07u); return;  /* 0041fcfe JMP 0x41fd07 */
}
__attribute__((noinline)) void fn_0041fd00(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0041fd00 MOV dword ptr [ESI + 0x8],0x0 */
    c->eip = 0x41fd00u; recomp_jump(c, 0x41fd07u); return;
}
__attribute__((noinline)) void fn_0041fd07(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[3]);  /* 0041fd07 MOVZX ECX,BL */
    c->r[0] = c->r[1];  /* 0041fd0a MOV EAX,ECX */
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 0041fd0c SHR EAX,0x3 */
    {   /* 0041fd0f CMP EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x41fd12u; recomp_jump(c, 0x41fd31u); return; }  /* 0041fd12 JAE 0x41fd31 */
    c->eip = 0x41fd12u; recomp_jump(c, 0x41fd14u); return;
}
__attribute__((noinline)) void fn_0041fd14(X86 *RECOMP_CTX c) {
    {   /* 0041fd14 AND ECX,0x80000007 */
        uint32_t r_ = (c->r[1] & 0x80000007u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x41fd1au; recomp_jump(c, 0x41fd21u); return; }  /* 0041fd1a JNS 0x41fd21 */
    c->eip = 0x41fd1au; recomp_jump(c, 0x41fd1cu); return;
}
__attribute__((noinline)) void fn_0041fd1c(X86 *RECOMP_CTX c) {
    {   /* 0041fd1c DEC ECX */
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
    {   /* 0041fd1d OR ECX,0xfffffff8 */
        uint32_t r_ = (c->r[1] | 0xfffffff8u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041fd20 INC ECX */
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
    c->eip = 0x41fd20u; recomp_jump(c, 0x41fd21u); return;
}
__attribute__((noinline)) void fn_0041fd21(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041fd21 MOV DL,0x1 */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((shl8_f(c, (uint8_t)c->r[2], (uint32_t)(uint8_t)c->r[1])) & 0xffu);  /* 0041fd23 SHL DL,CL */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + c->r[7] + 0x8u))) & 0xffu);  /* 0041fd25 MOV CL,byte ptr [EAX + EDI*0x1 + 0x8] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((~(uint8_t)c->r[2]) & 0xffu);  /* 0041fd29 NOT DL */
    {   /* 0041fd2b AND CL,DL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[2]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[0] + c->r[7] + 0x8u), (uint8_t)((uint8_t)c->r[1]));  /* 0041fd2d MOV byte ptr [EAX + EDI*0x1 + 0x8],CL */
    c->eip = 0x41fd2du; recomp_jump(c, 0x41fd31u); return;
}
__attribute__((noinline)) void fn_0041fd31(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 0041fd31 MOV ECX,dword ptr FS:[0x2c] */
    c->r[0] = rd32(0xb54440u);  /* 0041fd38 MOV EAX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0041fd3d MOV EAX,dword ptr [ECX + EAX*0x4] */
    {   /* 0041fd40 CMP EDI,dword ptr [EAX + 0xc] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[0] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41fd46u; recomp_jump(c, 0x41fd5cu); return; }  /* 0041fd46 JNE 0x41fd5c */
    c->eip = 0x41fd46u; recomp_jump(c, 0x41fd48u); return;
}
__attribute__((noinline)) void fn_0041fd48(X86 *RECOMP_CTX c) {
    {   /* 0041fd48 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x41fd4au; recomp_jump(c, 0x41fd5cu); return; }  /* 0041fd4a JL 0x41fd5c */
    c->eip = 0x41fd4au; recomp_jump(c, 0x41fd4cu); return;
}
__attribute__((noinline)) void fn_0041fd4c(X86 *RECOMP_CTX c) {
    {   /* 0041fd4c CMP EBX,0x5d */
        uint32_t a_ = c->r[3], b_ = 0x5du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x41fd4fu; recomp_jump(c, 0x41fd5cu); return; }  /* 0041fd4f JGE 0x41fd5c */
    c->eip = 0x41fd4fu; recomp_jump(c, 0x41fd51u); return;
}
__attribute__((noinline)) void fn_0041fd51(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + c->r[3] * 4u + 0x10u), (uint32_t)(0x0u));  /* 0041fd51 MOV dword ptr [EAX + EBX*0x4 + 0x10],0x0 */
    c->eip = 0x41fd51u; recomp_jump(c, 0x41fd5cu); return;
}
__attribute__((noinline)) void fn_0041fd5c(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 0041fd5c MOV ECX,0xad5b00 */
    {   /* 0041fd61 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fd66u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x41fd61u; recomp_jump(c, 0x41fd66u); return;
}
__attribute__((noinline)) void fn_0041fd66(X86 *RECOMP_CTX c) {
    {   /* 0041fd66 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x41fd66u; recomp_jump(c, 0x41fd67u); return;
}
__attribute__((noinline)) void fn_0041fd67(X86 *RECOMP_CTX c) {
    {   /* 0041fd67 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041fd68 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0041fd69 RET 0x8 */
}
__attribute__((noinline)) void fn_0041fd70(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0041fd70 MOV EAX,ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0041fd72 MOV dword ptr [EAX + 0x4],0x0 */
    {   /* 0041fd79 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[0] + 0x8u);  /* 0041fd7b LEA EDX,dword ptr [EAX + 0x8] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0041fd7e MOV dword ptr [EDX],ECX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0041fd80 MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0041fd83 MOV dword ptr [EDX + 0x8],ECX */
    wr32(c->r[0], (uint32_t)(0x9f0e08u));  /* 0041fd86 MOV dword ptr [EAX],0x9f0e08 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041fd8c RET */
}
__attribute__((noinline)) void fn_0041fd90(X86 *RECOMP_CTX c) {
    {   /* 0041fd90 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(0x9f0b94u));  /* 0041fd92 MOV dword ptr [ECX],0x9f0b94 */
    {   /* 0041fd98 CALL 0x41caf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fd9du);
        recomp_call(c, 0x41caf0u);
    }
    c->eip = 0x41fd98u; recomp_jump(c, 0x41fd9du); return;
}
__attribute__((noinline)) void fn_0041fd9d(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041fd9d RET */
}
__attribute__((noinline)) void fn_0041fda0(X86 *RECOMP_CTX c) {
    {   /* 0041fda0 SUB ESP,0x60 */
        uint32_t a_ = c->r[4], b_ = 0x60u;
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
    {   /* 0041fda3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fda4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fda5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0041fda6 MOV EBP,ECX */
    {   /* 0041fda8 PUSH 0x9f0e0c */
        uint32_t v_ = 0x9f0e0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 0041fdad MOV ECX,0xad5b00 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0041fdb2 MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 0041fdb6 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fdbbu);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x41fdb6u; recomp_jump(c, 0x41fdbbu); return;
}
__attribute__((noinline)) void fn_0041fdbb(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x4u));  /* 0041fdbb MOV ESI,dword ptr [EBP + 0x4] */
    {   /* 0041fdbe XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041fdc0 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x41fdc2u; recomp_jump(c, 0x420249u); return; }  /* 0041fdc2 JE 0x420249 */
    c->eip = 0x41fdc2u; recomp_jump(c, 0x41fdc8u); return;
}
__attribute__((noinline)) void fn_0041fdc8(X86 *RECOMP_CTX c) {
    {   /* 0041fdc8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 0041fdc9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x41fdc9u; recomp_jump(c, 0x41fdd0u); return;
}
__attribute__((noinline)) void fn_0041fdd0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x4u)));  /* 0041fdd0 MOVZX EAX,byte ptr [ESI + 0x4] */
    {   /* 0041fdd4 ADD EAX,-0x4 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffcu;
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
    {   /* 0041fdd7 CMP EAX,0x54 */
        uint32_t a_ = c->r[0], b_ = 0x54u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x41fddau; recomp_jump(c, 0x42023du); return; }  /* 0041fdda JA 0x42023d */
    c->eip = 0x41fddau; recomp_jump(c, 0x41fde0u); return;
}
__attribute__((noinline)) void fn_0041fde0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x4202d4u)));  /* 0041fde0 MOVZX EAX,byte ptr [EAX + 0x4202d4] */
    {   /* 0041fde7 JMP dword ptr [EAX*0x4 + 0x42025c] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x42025cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0041fdee(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[6] + 0xcu)));  /* 0041fdee MOVZX ECX,byte ptr [ESI + 0xc] */
    {   /* 0041fdf2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0041fdf4 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0041fdf8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fdf9 PUSH 0x54434158 */
        uint32_t v_ = 0x54434158u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0041fdfe MOV dword ptr [ESP + 0x20],ECX */
    {   /* 0041fe02 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fe07u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41fe02u; recomp_jump(c, 0x41fe07u); return;
}
__attribute__((noinline)) void fn_0041fe07(X86 *RECOMP_CTX c) {
    {   /* 0041fe07 ADD ESP,0xc */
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
    c->eip = 0x41fe0au; recomp_jump(c, 0x42023du); return;  /* 0041fe0a JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041fe0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0041fe0f MOV EAX,dword ptr [ESI + 0xc] */
    wr8((c->r[4] + 0x44u), (uint8_t)(0x0u));  /* 0041fe12 MOV byte ptr [ESP + 0x44],0x0 */
    wr8((c->r[4] + 0x4cu), (uint8_t)(0x0u));  /* 0041fe17 MOV byte ptr [ESP + 0x4c],0x0 */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 0041fe1c MOV dword ptr [ESP + 0x48],EBX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x8u))) & 0xffu);  /* 0041fe20 MOV CL,byte ptr [EAX + 0x8] */
    wr8((c->r[4] + 0x4cu), (uint8_t)((uint8_t)c->r[1]));  /* 0041fe23 MOV byte ptr [ESP + 0x4c],CL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0041fe27 MOV DL,byte ptr [EAX] */
    wr8((c->r[4] + 0x44u), (uint8_t)((uint8_t)c->r[2]));  /* 0041fe29 MOV byte ptr [ESP + 0x44],DL */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0041fe2d MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0041fe30 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x41fe32u; recomp_jump(c, 0x41fe3du); return; }  /* 0041fe32 JE 0x41fe3d */
    c->eip = 0x41fe32u; recomp_jump(c, 0x41fe34u); return;
}
__attribute__((noinline)) void fn_0041fe34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041fe34 MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 0041fe37 MOV dword ptr [ESP + 0x48],EAX */
    c->eip = 0x41fe3bu; recomp_jump(c, 0x41fe41u); return;  /* 0041fe3b JMP 0x41fe41 */
}
__attribute__((noinline)) void fn_0041fe3d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 0041fe3d MOV dword ptr [ESP + 0x48],EBX */
    c->eip = 0x41fe3du; recomp_jump(c, 0x41fe41u); return;
}
__attribute__((noinline)) void fn_0041fe41(X86 *RECOMP_CTX c) {
    {   /* 0041fe41 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x48u);  /* 0041fe43 LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 0041fe47 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fe48 PUSH 0x434f4c58 */
        uint32_t v_ = 0x434f4c58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fe4d CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fe52u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41fe4du; recomp_jump(c, 0x41fe52u); return;
}
__attribute__((noinline)) void fn_0041fe52(X86 *RECOMP_CTX c) {
    {   /* 0041fe52 ADD ESP,0xc */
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
    c->eip = 0x41fe55u; recomp_jump(c, 0x42023du); return;  /* 0041fe55 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041fe5a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0041fe5a MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0041fe5d CALL 0x42a270 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fe62u);
        recomp_call(c, 0x42a270u);
    }
    c->eip = 0x41fe5du; recomp_jump(c, 0x41fe62u); return;
}
__attribute__((noinline)) void fn_0041fe62(X86 *RECOMP_CTX c) {
    c->eip = 0x41fe62u; recomp_jump(c, 0x42023du); return;  /* 0041fe62 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041fe67(X86 *RECOMP_CTX c) {
    {   /* 0041fe67 PUSH 0x4b524d58 */
        uint32_t v_ = 0x4b524d58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fe6c CALL 0x465ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fe71u);
        recomp_call(c, 0x465ba0u);
    }
    c->eip = 0x41fe6cu; recomp_jump(c, 0x41fe71u); return;
}
__attribute__((noinline)) void fn_0041fe71(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0041fe71 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0041fe74 ADD ESP,0x4 */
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
    {   /* 0041fe77 CALL 0x429c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fe7cu);
        recomp_call(c, 0x429c00u);
    }
    c->eip = 0x41fe77u; recomp_jump(c, 0x41fe7cu); return;
}
__attribute__((noinline)) void fn_0041fe7c(X86 *RECOMP_CTX c) {
    c->eip = 0x41fe7cu; recomp_jump(c, 0x42023du); return;  /* 0041fe7c JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041fe81(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0041fe81 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 0041fe84 MOV EAX,dword ptr [EDX + 0xc] */
    {   /* 0041fe87 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0041fe89 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0041fe8d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fe8e PUSH 0x4e574f58 */
        uint32_t v_ = 0x4e574f58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0041fe93 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0041fe97 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fe9cu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41fe97u; recomp_jump(c, 0x41fe9cu); return;
}
__attribute__((noinline)) void fn_0041fe9c(X86 *RECOMP_CTX c) {
    {   /* 0041fe9c ADD ESP,0xc */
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
    c->eip = 0x41fe9fu; recomp_jump(c, 0x42023du); return;  /* 0041fe9f JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041fea4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0041fea4 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 0041fea7 MOV EAX,dword ptr [EDX + 0xc] */
    {   /* 0041feaa PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0041feac LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0041feb0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041feb1 PUSH 0x424c4758 */
        uint32_t v_ = 0x424c4758u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0041feb6 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 0041feba CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41febfu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41febau; recomp_jump(c, 0x41febfu); return;
}
__attribute__((noinline)) void fn_0041febf(X86 *RECOMP_CTX c) {
    {   /* 0041febf ADD ESP,0xc */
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
    c->eip = 0x41fec2u; recomp_jump(c, 0x42023du); return;  /* 0041fec2 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041fec7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0041fec7 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 0041feca PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0041fecc LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0041fed0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fed1 PUSH 0x4b4e5258 */
        uint32_t v_ = 0x4b4e5258u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0041fed6 MOV dword ptr [ESP + 0x20],EDX */
    {   /* 0041feda CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fedfu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41fedau; recomp_jump(c, 0x41fedfu); return;
}
__attribute__((noinline)) void fn_0041fedf(X86 *RECOMP_CTX c) {
    {   /* 0041fedf ADD ESP,0xc */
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
    c->eip = 0x41fee2u; recomp_jump(c, 0x42023du); return;  /* 0041fee2 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041fee7(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[6] + 0xcu)));  /* 0041fee7 MOVSX ECX,word ptr [ESI + 0xc] */
    {   /* 0041feeb PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0041feed LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0041fef1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041fef2 PUSH 0x544e4358 */
        uint32_t v_ = 0x544e4358u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0041fef7 MOV dword ptr [ESP + 0x20],ECX */
    {   /* 0041fefb CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ff00u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41fefbu; recomp_jump(c, 0x41ff00u); return;
}
__attribute__((noinline)) void fn_0041ff00(X86 *RECOMP_CTX c) {
    {   /* 0041ff00 ADD ESP,0xc */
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
    c->eip = 0x41ff03u; recomp_jump(c, 0x42023du); return;  /* 0041ff03 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041ff08(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 0041ff08 FLD float ptr [ESI + 0xc] */
    {   /* 0041ff0b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ff10u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x41ff0bu; recomp_jump(c, 0x41ff10u); return;
}
__attribute__((noinline)) void fn_0041ff10(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0041ff10 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0041ff14 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0041ff16 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0041ff1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ff1b PUSH 0x544c4858 */
        uint32_t v_ = 0x544c4858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ff20 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ff25u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41ff20u; recomp_jump(c, 0x41ff25u); return;
}
__attribute__((noinline)) void fn_0041ff25(X86 *RECOMP_CTX c) {
    {   /* 0041ff25 ADD ESP,0xc */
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
    c->eip = 0x41ff28u; recomp_jump(c, 0x42023du); return;  /* 0041ff28 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041ff2d(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[6] + 0xcu)));  /* 0041ff2d MOVZX ECX,byte ptr [ESI + 0xc] */
    {   /* 0041ff31 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0041ff33 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0041ff37 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ff38 PUSH 0x45535558 */
        uint32_t v_ = 0x45535558u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0041ff3d MOV dword ptr [ESP + 0x20],ECX */
    {   /* 0041ff41 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ff46u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41ff41u; recomp_jump(c, 0x41ff46u); return;
}
__attribute__((noinline)) void fn_0041ff46(X86 *RECOMP_CTX c) {
    {   /* 0041ff46 ADD ESP,0xc */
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
    c->eip = 0x41ff49u; recomp_jump(c, 0x42023du); return;  /* 0041ff49 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041ff4e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0041ff4e MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0041ff51 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0041ff53 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0041ff57 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ff58 PUSH 0x4d495458 */
        uint32_t v_ = 0x4d495458u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0041ff5d MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 0041ff61 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ff66u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41ff61u; recomp_jump(c, 0x41ff66u); return;
}
__attribute__((noinline)) void fn_0041ff66(X86 *RECOMP_CTX c) {
    {   /* 0041ff66 ADD ESP,0xc */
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
    c->eip = 0x41ff69u; recomp_jump(c, 0x42023du); return;  /* 0041ff69 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041ff6e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0041ff6e MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 0041ff71 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0041ff73 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0041ff77 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ff78 PUSH 0x47484358 */
        uint32_t v_ = 0x47484358u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0041ff7d MOV dword ptr [ESP + 0x30],EDX */
    {   /* 0041ff81 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ff86u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41ff81u; recomp_jump(c, 0x41ff86u); return;
}
__attribute__((noinline)) void fn_0041ff86(X86 *RECOMP_CTX c) {
    {   /* 0041ff86 ADD ESP,0xc */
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
    c->eip = 0x41ff89u; recomp_jump(c, 0x42023du); return;  /* 0041ff89 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041ff8e(X86 *RECOMP_CTX c) {
    {   /* 0041ff8e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xcu);  /* 0041ff90 LEA ECX,dword ptr [ESI + 0xc] */
    {   /* 0041ff93 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ff94 PUSH 0x4c4f5358 */
        uint32_t v_ = 0x4c4f5358u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ff99 CALL 0x465bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ff9eu);
        recomp_call(c, 0x465bc0u);
    }
    c->eip = 0x41ff99u; recomp_jump(c, 0x41ff9eu); return;
}
__attribute__((noinline)) void fn_0041ff9e(X86 *RECOMP_CTX c) {
    {   /* 0041ff9e ADD ESP,0xc */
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
    c->eip = 0x41ffa1u; recomp_jump(c, 0x42023du); return;  /* 0041ffa1 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041ffa6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0041ffa6 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 0041ffa9 MOV EAX,dword ptr [EDX + 0xc] */
    {   /* 0041ffac PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0041ffae LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0041ffb2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ffb3 PUSH 0x4e535058 */
        uint32_t v_ = 0x4e535058u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0041ffb8 MOV dword ptr [ESP + 0x34],EAX */
    {   /* 0041ffbc CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ffc1u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41ffbcu; recomp_jump(c, 0x41ffc1u); return;
}
__attribute__((noinline)) void fn_0041ffc1(X86 *RECOMP_CTX c) {
    {   /* 0041ffc1 ADD ESP,0xc */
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
    c->eip = 0x41ffc4u; recomp_jump(c, 0x42023du); return;  /* 0041ffc4 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041ffc9(X86 *RECOMP_CTX c) {
    {   /* 0041ffc9 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0041ffcb MOV ECX,EBP */
    {   /* 0041ffcd CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41ffd2u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41ffcdu; recomp_jump(c, 0x41ffd2u); return;
}
__attribute__((noinline)) void fn_0041ffd2(X86 *RECOMP_CTX c) {
    {   /* 0041ffd2 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x41ffd4u; recomp_jump(c, 0x41ffdau); return; }  /* 0041ffd4 JNE 0x41ffda */
    c->eip = 0x41ffd4u; recomp_jump(c, 0x41ffd6u); return;
}
__attribute__((noinline)) void fn_0041ffd6(X86 *RECOMP_CTX c) {
    {   /* 0041ffd6 OR AL,0xff */
        uint32_t r_ = ((uint8_t)c->r[0] | 0xffu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41ffd8u; recomp_jump(c, 0x41ffddu); return;  /* 0041ffd8 JMP 0x41ffdd */
}
__attribute__((noinline)) void fn_0041ffda(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xcu))) & 0xffu);  /* 0041ffda MOV AL,byte ptr [EAX + 0xc] */
    c->eip = 0x41ffdau; recomp_jump(c, 0x41ffddu); return;
}
__attribute__((noinline)) void fn_0041ffdd(X86 *RECOMP_CTX c) {
    {   /* 0041ffdd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x17u);  /* 0041ffdf LEA EDX,dword ptr [ESP + 0x17] */
    {   /* 0041ffe3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041ffe4 PUSH 0x44455358 */
        uint32_t v_ = 0x44455358u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x1fu), (uint8_t)((uint8_t)c->r[0]));  /* 0041ffe9 MOV byte ptr [ESP + 0x1f],AL */
    {   /* 0041ffed CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41fff2u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x41ffedu; recomp_jump(c, 0x41fff2u); return;
}
__attribute__((noinline)) void fn_0041fff2(X86 *RECOMP_CTX c) {
    {   /* 0041fff2 ADD ESP,0xc */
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
    c->eip = 0x41fff5u; recomp_jump(c, 0x42023du); return;  /* 0041fff5 JMP 0x42023d */
}
__attribute__((noinline)) void fn_0041fffa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 0041fffa MOV EDI,dword ptr [ESI + 0xc] */
    {   /* 0041fffd CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x41ffffu; recomp_jump(c, 0x420006u); return; }  /* 0041ffff JE 0x420006 */
    c->eip = 0x41ffffu; recomp_jump(c, 0x420001u); return;
}
bool unit_0041d4e7(X86* c, uint32_t va) {
    switch (va) {
    case 0x41d4e7: fn_0041d4e7(c); return true;
    case 0x41d4eb: fn_0041d4eb(c); return true;
    case 0x41d4ec: fn_0041d4ec(c); return true;
    case 0x41d4f0: fn_0041d4f0(c); return true;
    case 0x41d4f7: fn_0041d4f7(c); return true;
    case 0x41d4fb: fn_0041d4fb(c); return true;
    case 0x41d4fe: fn_0041d4fe(c); return true;
    case 0x41d510: fn_0041d510(c); return true;
    case 0x41d517: fn_0041d517(c); return true;
    case 0x41d51b: fn_0041d51b(c); return true;
    case 0x41d51c: fn_0041d51c(c); return true;
    case 0x41d520: fn_0041d520(c); return true;
    case 0x41d541: fn_0041d541(c); return true;
    case 0x41d547: fn_0041d547(c); return true;
    case 0x41d54e: fn_0041d54e(c); return true;
    case 0x41d55d: fn_0041d55d(c); return true;
    case 0x41d569: fn_0041d569(c); return true;
    case 0x41d56b: fn_0041d56b(c); return true;
    case 0x41d57b: fn_0041d57b(c); return true;
    case 0x41d57d: fn_0041d57d(c); return true;
    case 0x41d590: fn_0041d590(c); return true;
    case 0x41d5b1: fn_0041d5b1(c); return true;
    case 0x41d5b7: fn_0041d5b7(c); return true;
    case 0x41d5c0: fn_0041d5c0(c); return true;
    case 0x41d5df: fn_0041d5df(c); return true;
    case 0x41d5e6: fn_0041d5e6(c); return true;
    case 0x41d5f9: fn_0041d5f9(c); return true;
    case 0x41d605: fn_0041d605(c); return true;
    case 0x41d609: fn_0041d609(c); return true;
    case 0x41d60b: fn_0041d60b(c); return true;
    case 0x41d61b: fn_0041d61b(c); return true;
    case 0x41d630: fn_0041d630(c); return true;
    case 0x41d651: fn_0041d651(c); return true;
    case 0x41d657: fn_0041d657(c); return true;
    case 0x41d65e: fn_0041d65e(c); return true;
    case 0x41d66d: fn_0041d66d(c); return true;
    case 0x41d674: fn_0041d674(c); return true;
    case 0x41d676: fn_0041d676(c); return true;
    case 0x41d686: fn_0041d686(c); return true;
    case 0x41d688: fn_0041d688(c); return true;
    case 0x41d6a0: fn_0041d6a0(c); return true;
    case 0x41d6c1: fn_0041d6c1(c); return true;
    case 0x41d6c8: fn_0041d6c8(c); return true;
    case 0x41d6cc: fn_0041d6cc(c); return true;
    case 0x41d6e2: fn_0041d6e2(c); return true;
    case 0x41d6e9: fn_0041d6e9(c); return true;
    case 0x41d6fc: fn_0041d6fc(c); return true;
    case 0x41d704: fn_0041d704(c); return true;
    case 0x41d706: fn_0041d706(c); return true;
    case 0x41d708: fn_0041d708(c); return true;
    case 0x41d718: fn_0041d718(c); return true;
    case 0x41d730: fn_0041d730(c); return true;
    case 0x41d750: fn_0041d750(c); return true;
    case 0x41d754: fn_0041d754(c); return true;
    case 0x41d76d: fn_0041d76d(c); return true;
    case 0x41d774: fn_0041d774(c); return true;
    case 0x41d787: fn_0041d787(c); return true;
    case 0x41d793: fn_0041d793(c); return true;
    case 0x41d795: fn_0041d795(c); return true;
    case 0x41d797: fn_0041d797(c); return true;
    case 0x41d7a7: fn_0041d7a7(c); return true;
    case 0x41d7c0: fn_0041d7c0(c); return true;
    case 0x41d7e0: fn_0041d7e0(c); return true;
    case 0x41d7e4: fn_0041d7e4(c); return true;
    case 0x41d7fd: fn_0041d7fd(c); return true;
    case 0x41d804: fn_0041d804(c); return true;
    case 0x41d817: fn_0041d817(c); return true;
    case 0x41d823: fn_0041d823(c); return true;
    case 0x41d825: fn_0041d825(c); return true;
    case 0x41d827: fn_0041d827(c); return true;
    case 0x41d837: fn_0041d837(c); return true;
    case 0x41d850: fn_0041d850(c); return true;
    case 0x41d870: fn_0041d870(c); return true;
    case 0x41d874: fn_0041d874(c); return true;
    case 0x41d88d: fn_0041d88d(c); return true;
    case 0x41d894: fn_0041d894(c); return true;
    case 0x41d8a7: fn_0041d8a7(c); return true;
    case 0x41d8b3: fn_0041d8b3(c); return true;
    case 0x41d8b5: fn_0041d8b5(c); return true;
    case 0x41d8b7: fn_0041d8b7(c); return true;
    case 0x41d8c7: fn_0041d8c7(c); return true;
    case 0x41d8e0: fn_0041d8e0(c); return true;
    case 0x41d900: fn_0041d900(c); return true;
    case 0x41d904: fn_0041d904(c); return true;
    case 0x41d91d: fn_0041d91d(c); return true;
    case 0x41d924: fn_0041d924(c); return true;
    case 0x41d937: fn_0041d937(c); return true;
    case 0x41d943: fn_0041d943(c); return true;
    case 0x41d945: fn_0041d945(c); return true;
    case 0x41d947: fn_0041d947(c); return true;
    case 0x41d957: fn_0041d957(c); return true;
    case 0x41d970: fn_0041d970(c); return true;
    case 0x41d990: fn_0041d990(c); return true;
    case 0x41d994: fn_0041d994(c); return true;
    case 0x41d9ad: fn_0041d9ad(c); return true;
    case 0x41d9b4: fn_0041d9b4(c); return true;
    case 0x41d9c7: fn_0041d9c7(c); return true;
    case 0x41d9d3: fn_0041d9d3(c); return true;
    case 0x41d9d5: fn_0041d9d5(c); return true;
    case 0x41d9d7: fn_0041d9d7(c); return true;
    case 0x41d9e7: fn_0041d9e7(c); return true;
    case 0x41da00: fn_0041da00(c); return true;
    case 0x41da20: fn_0041da20(c); return true;
    case 0x41da24: fn_0041da24(c); return true;
    case 0x41da3d: fn_0041da3d(c); return true;
    case 0x41da44: fn_0041da44(c); return true;
    case 0x41da57: fn_0041da57(c); return true;
    case 0x41da63: fn_0041da63(c); return true;
    case 0x41da65: fn_0041da65(c); return true;
    case 0x41da67: fn_0041da67(c); return true;
    case 0x41da77: fn_0041da77(c); return true;
    case 0x41dab0: fn_0041dab0(c); return true;
    case 0x41dad0: fn_0041dad0(c); return true;
    case 0x41dad4: fn_0041dad4(c); return true;
    case 0x41daed: fn_0041daed(c); return true;
    case 0x41daf4: fn_0041daf4(c); return true;
    case 0x41db07: fn_0041db07(c); return true;
    case 0x41db13: fn_0041db13(c); return true;
    case 0x41db15: fn_0041db15(c); return true;
    case 0x41db17: fn_0041db17(c); return true;
    case 0x41db27: fn_0041db27(c); return true;
    case 0x41db40: fn_0041db40(c); return true;
    case 0x41db47: fn_0041db47(c); return true;
    case 0x41db4b: fn_0041db4b(c); return true;
    case 0x41db52: fn_0041db52(c); return true;
    case 0x41db60: fn_0041db60(c); return true;
    case 0x41db83: fn_0041db83(c); return true;
    case 0x41db85: fn_0041db85(c); return true;
    case 0x41db8d: fn_0041db8d(c); return true;
    case 0x41db91: fn_0041db91(c); return true;
    case 0x41db98: fn_0041db98(c); return true;
    case 0x41dbab: fn_0041dbab(c); return true;
    case 0x41dbb2: fn_0041dbb2(c); return true;
    case 0x41dbb4: fn_0041dbb4(c); return true;
    case 0x41dbb6: fn_0041dbb6(c); return true;
    case 0x41dbc6: fn_0041dbc6(c); return true;
    case 0x41dbd8: fn_0041dbd8(c); return true;
    case 0x41dbdc: fn_0041dbdc(c); return true;
    case 0x41dbe5: fn_0041dbe5(c); return true;
    case 0x41dc00: fn_0041dc00(c); return true;
    case 0x41dc24: fn_0041dc24(c); return true;
    case 0x41dc2b: fn_0041dc2b(c); return true;
    case 0x41dc2d: fn_0041dc2d(c); return true;
    case 0x41dc35: fn_0041dc35(c); return true;
    case 0x41dc3d: fn_0041dc3d(c); return true;
    case 0x41dc44: fn_0041dc44(c); return true;
    case 0x41dc57: fn_0041dc57(c); return true;
    case 0x41dc5e: fn_0041dc5e(c); return true;
    case 0x41dc60: fn_0041dc60(c); return true;
    case 0x41dc62: fn_0041dc62(c); return true;
    case 0x41dc72: fn_0041dc72(c); return true;
    case 0x41dc84: fn_0041dc84(c); return true;
    case 0x41dc88: fn_0041dc88(c); return true;
    case 0x41dc8c: fn_0041dc8c(c); return true;
    case 0x41dc93: fn_0041dc93(c); return true;
    case 0x41dc95: fn_0041dc95(c); return true;
    case 0x41dc9d: fn_0041dc9d(c); return true;
    case 0x41dca1: fn_0041dca1(c); return true;
    case 0x41dca8: fn_0041dca8(c); return true;
    case 0x41dcbb: fn_0041dcbb(c); return true;
    case 0x41dcc2: fn_0041dcc2(c); return true;
    case 0x41dcc4: fn_0041dcc4(c); return true;
    case 0x41dcc8: fn_0041dcc8(c); return true;
    case 0x41dcca: fn_0041dcca(c); return true;
    case 0x41dcd1: fn_0041dcd1(c); return true;
    case 0x41dcf0: fn_0041dcf0(c); return true;
    case 0x41dd11: fn_0041dd11(c); return true;
    case 0x41dd18: fn_0041dd18(c); return true;
    case 0x41dd2b: fn_0041dd2b(c); return true;
    case 0x41dd32: fn_0041dd32(c); return true;
    case 0x41dd34: fn_0041dd34(c); return true;
    case 0x41dd36: fn_0041dd36(c); return true;
    case 0x41dd46: fn_0041dd46(c); return true;
    case 0x41dd60: fn_0041dd60(c); return true;
    case 0x41dd70: fn_0041dd70(c); return true;
    case 0x41dd92: fn_0041dd92(c); return true;
    case 0x41dd94: fn_0041dd94(c); return true;
    case 0x41dd9c: fn_0041dd9c(c); return true;
    case 0x41dda0: fn_0041dda0(c); return true;
    case 0x41dda7: fn_0041dda7(c); return true;
    case 0x41ddba: fn_0041ddba(c); return true;
    case 0x41ddc1: fn_0041ddc1(c); return true;
    case 0x41ddc3: fn_0041ddc3(c); return true;
    case 0x41ddc5: fn_0041ddc5(c); return true;
    case 0x41ddd5: fn_0041ddd5(c); return true;
    case 0x41dde7: fn_0041dde7(c); return true;
    case 0x41ddeb: fn_0041ddeb(c); return true;
    case 0x41ddf4: fn_0041ddf4(c); return true;
    case 0x41de10: fn_0041de10(c); return true;
    case 0x41de30: fn_0041de30(c); return true;
    case 0x41de34: fn_0041de34(c); return true;
    case 0x41de3b: fn_0041de3b(c); return true;
    case 0x41de4e: fn_0041de4e(c); return true;
    case 0x41de5a: fn_0041de5a(c); return true;
    case 0x41de5c: fn_0041de5c(c); return true;
    case 0x41de5e: fn_0041de5e(c); return true;
    case 0x41de6e: fn_0041de6e(c); return true;
    case 0x41de80: fn_0041de80(c); return true;
    case 0x41dea0: fn_0041dea0(c); return true;
    case 0x41dec0: fn_0041dec0(c); return true;
    case 0x41dec4: fn_0041dec4(c); return true;
    case 0x41decb: fn_0041decb(c); return true;
    case 0x41dede: fn_0041dede(c); return true;
    case 0x41def9: fn_0041def9(c); return true;
    case 0x41defb: fn_0041defb(c); return true;
    case 0x41defd: fn_0041defd(c); return true;
    case 0x41df0d: fn_0041df0d(c); return true;
    case 0x41df1f: fn_0041df1f(c); return true;
    case 0x41df27: fn_0041df27(c); return true;
    case 0x41df2b: fn_0041df2b(c); return true;
    case 0x41df60: fn_0041df60(c); return true;
    case 0x41df67: fn_0041df67(c); return true;
    case 0x41df70: fn_0041df70(c); return true;
    case 0x41df77: fn_0041df77(c); return true;
    case 0x41df80: fn_0041df80(c); return true;
    case 0x41df87: fn_0041df87(c); return true;
    case 0x41dfa0: fn_0041dfa0(c); return true;
    case 0x41dfa7: fn_0041dfa7(c); return true;
    case 0x41dfb0: fn_0041dfb0(c); return true;
    case 0x41dfb7: fn_0041dfb7(c); return true;
    case 0x41dfc0: fn_0041dfc0(c); return true;
    case 0x41dfc7: fn_0041dfc7(c); return true;
    case 0x41dfd0: fn_0041dfd0(c); return true;
    case 0x41dfd7: fn_0041dfd7(c); return true;
    case 0x41dfe0: fn_0041dfe0(c); return true;
    case 0x41dfe7: fn_0041dfe7(c); return true;
    case 0x41dff0: fn_0041dff0(c); return true;
    case 0x41dff7: fn_0041dff7(c); return true;
    case 0x41e000: fn_0041e000(c); return true;
    case 0x41e007: fn_0041e007(c); return true;
    case 0x41e010: fn_0041e010(c); return true;
    case 0x41e017: fn_0041e017(c); return true;
    case 0x41e020: fn_0041e020(c); return true;
    case 0x41e027: fn_0041e027(c); return true;
    case 0x41e030: fn_0041e030(c); return true;
    case 0x41e037: fn_0041e037(c); return true;
    case 0x41e040: fn_0041e040(c); return true;
    case 0x41e047: fn_0041e047(c); return true;
    case 0x41e04b: fn_0041e04b(c); return true;
    case 0x41e052: fn_0041e052(c); return true;
    case 0x41e060: fn_0041e060(c); return true;
    case 0x41e067: fn_0041e067(c); return true;
    case 0x41e070: fn_0041e070(c); return true;
    case 0x41e080: fn_0041e080(c); return true;
    case 0x41e088: fn_0041e088(c); return true;
    case 0x41e090: fn_0041e090(c); return true;
    case 0x41e097: fn_0041e097(c); return true;
    case 0x41e0a0: fn_0041e0a0(c); return true;
    case 0x41e0a7: fn_0041e0a7(c); return true;
    case 0x41e0b0: fn_0041e0b0(c); return true;
    case 0x41e0ba: fn_0041e0ba(c); return true;
    case 0x41e0be: fn_0041e0be(c); return true;
    case 0x41e0ca: fn_0041e0ca(c); return true;
    case 0x41e0f0: fn_0041e0f0(c); return true;
    case 0x41e0fa: fn_0041e0fa(c); return true;
    case 0x41e0fe: fn_0041e0fe(c); return true;
    case 0x41e10a: fn_0041e10a(c); return true;
    case 0x41e130: fn_0041e130(c); return true;
    case 0x41e13b: fn_0041e13b(c); return true;
    case 0x41e13f: fn_0041e13f(c); return true;
    case 0x41e14b: fn_0041e14b(c); return true;
    case 0x41e180: fn_0041e180(c); return true;
    case 0x41e18b: fn_0041e18b(c); return true;
    case 0x41e18f: fn_0041e18f(c); return true;
    case 0x41e19b: fn_0041e19b(c); return true;
    case 0x41e1d0: fn_0041e1d0(c); return true;
    case 0x41e1d7: fn_0041e1d7(c); return true;
    case 0x41e1db: fn_0041e1db(c); return true;
    case 0x41e1df: fn_0041e1df(c); return true;
    case 0x41e1f0: fn_0041e1f0(c); return true;
    case 0x41e1f7: fn_0041e1f7(c); return true;
    case 0x41e1fb: fn_0041e1fb(c); return true;
    case 0x41e200: fn_0041e200(c); return true;
    case 0x41e210: fn_0041e210(c); return true;
    case 0x41e217: fn_0041e217(c); return true;
    case 0x41e21b: fn_0041e21b(c); return true;
    case 0x41e229: fn_0041e229(c); return true;
    case 0x41e240: fn_0041e240(c); return true;
    case 0x41e247: fn_0041e247(c); return true;
    case 0x41e24b: fn_0041e24b(c); return true;
    case 0x41e24c: fn_0041e24c(c); return true;
    case 0x41e250: fn_0041e250(c); return true;
    case 0x41e257: fn_0041e257(c); return true;
    case 0x41e25b: fn_0041e25b(c); return true;
    case 0x41e262: fn_0041e262(c); return true;
    case 0x41e270: fn_0041e270(c); return true;
    case 0x41e277: fn_0041e277(c); return true;
    case 0x41e27b: fn_0041e27b(c); return true;
    case 0x41e27c: fn_0041e27c(c); return true;
    case 0x41e280: fn_0041e280(c); return true;
    case 0x41e287: fn_0041e287(c); return true;
    case 0x41e28b: fn_0041e28b(c); return true;
    case 0x41e28c: fn_0041e28c(c); return true;
    case 0x41e2a0: fn_0041e2a0(c); return true;
    case 0x41e2a7: fn_0041e2a7(c); return true;
    case 0x41e2ab: fn_0041e2ab(c); return true;
    case 0x41e2ac: fn_0041e2ac(c); return true;
    case 0x41e2b0: fn_0041e2b0(c); return true;
    case 0x41e2d4: fn_0041e2d4(c); return true;
    case 0x41e2dc: fn_0041e2dc(c); return true;
    case 0x41e2e0: fn_0041e2e0(c); return true;
    case 0x41e2e7: fn_0041e2e7(c); return true;
    case 0x41e2eb: fn_0041e2eb(c); return true;
    case 0x41e2f4: fn_0041e2f4(c); return true;
    case 0x41e2f8: fn_0041e2f8(c); return true;
    case 0x41e2ff: fn_0041e2ff(c); return true;
    case 0x41e312: fn_0041e312(c); return true;
    case 0x41e31a: fn_0041e31a(c); return true;
    case 0x41e31c: fn_0041e31c(c); return true;
    case 0x41e31e: fn_0041e31e(c); return true;
    case 0x41e32e: fn_0041e32e(c); return true;
    case 0x41e341: fn_0041e341(c); return true;
    case 0x41e344: fn_0041e344(c); return true;
    case 0x41e360: fn_0041e360(c); return true;
    case 0x41e367: fn_0041e367(c); return true;
    case 0x41e36b: fn_0041e36b(c); return true;
    case 0x41e36f: fn_0041e36f(c); return true;
    case 0x41e380: fn_0041e380(c); return true;
    case 0x41e387: fn_0041e387(c); return true;
    case 0x41e38b: fn_0041e38b(c); return true;
    case 0x41e38f: fn_0041e38f(c); return true;
    case 0x41e3a0: fn_0041e3a0(c); return true;
    case 0x41e3a7: fn_0041e3a7(c); return true;
    case 0x41e3ab: fn_0041e3ab(c); return true;
    case 0x41e3af: fn_0041e3af(c); return true;
    case 0x41e3c0: fn_0041e3c0(c); return true;
    case 0x41e3c7: fn_0041e3c7(c); return true;
    case 0x41e3cb: fn_0041e3cb(c); return true;
    case 0x41e3cf: fn_0041e3cf(c); return true;
    case 0x41e3e0: fn_0041e3e0(c); return true;
    case 0x41e3e7: fn_0041e3e7(c); return true;
    case 0x41e3eb: fn_0041e3eb(c); return true;
    case 0x41e3ef: fn_0041e3ef(c); return true;
    case 0x41e400: fn_0041e400(c); return true;
    case 0x41e407: fn_0041e407(c); return true;
    case 0x41e40b: fn_0041e40b(c); return true;
    case 0x41e40f: fn_0041e40f(c); return true;
    case 0x41e420: fn_0041e420(c); return true;
    case 0x41e441: fn_0041e441(c); return true;
    case 0x41e447: fn_0041e447(c); return true;
    case 0x41e44e: fn_0041e44e(c); return true;
    case 0x41e455: fn_0041e455(c); return true;
    case 0x41e46f: fn_0041e46f(c); return true;
    case 0x41e476: fn_0041e476(c); return true;
    case 0x41e489: fn_0041e489(c); return true;
    case 0x41e495: fn_0041e495(c); return true;
    case 0x41e497: fn_0041e497(c); return true;
    case 0x41e499: fn_0041e499(c); return true;
    case 0x41e4a9: fn_0041e4a9(c); return true;
    case 0x41e4c0: fn_0041e4c0(c); return true;
    case 0x41e4c7: fn_0041e4c7(c); return true;
    case 0x41e4cb: fn_0041e4cb(c); return true;
    case 0x41e4cf: fn_0041e4cf(c); return true;
    case 0x41e4e0: fn_0041e4e0(c); return true;
    case 0x41e4e7: fn_0041e4e7(c); return true;
    case 0x41e4eb: fn_0041e4eb(c); return true;
    case 0x41e4ef: fn_0041e4ef(c); return true;
    case 0x41e500: fn_0041e500(c); return true;
    case 0x41e513: fn_0041e513(c); return true;
    case 0x41e51c: fn_0041e51c(c); return true;
    case 0x41e520: fn_0041e520(c); return true;
    case 0x41e52c: fn_0041e52c(c); return true;
    case 0x41e53a: fn_0041e53a(c); return true;
    case 0x41e53c: fn_0041e53c(c); return true;
    case 0x41e543: fn_0041e543(c); return true;
    case 0x41e54d: fn_0041e54d(c); return true;
    case 0x41e552: fn_0041e552(c); return true;
    case 0x41e556: fn_0041e556(c); return true;
    case 0x41e558: fn_0041e558(c); return true;
    case 0x41e562: fn_0041e562(c); return true;
    case 0x41e5c0: fn_0041e5c0(c); return true;
    case 0x41e5d2: fn_0041e5d2(c); return true;
    case 0x41e5da: fn_0041e5da(c); return true;
    case 0x41e5e0: fn_0041e5e0(c); return true;
    case 0x41e5e4: fn_0041e5e4(c); return true;
    case 0x41e5f0: fn_0041e5f0(c); return true;
    case 0x41e5fe: fn_0041e5fe(c); return true;
    case 0x41e60a: fn_0041e60a(c); return true;
    case 0x41e618: fn_0041e618(c); return true;
    case 0x41e61f: fn_0041e61f(c); return true;
    case 0x41e629: fn_0041e629(c); return true;
    case 0x41e62e: fn_0041e62e(c); return true;
    case 0x41e638: fn_0041e638(c); return true;
    case 0x41e6e0: fn_0041e6e0(c); return true;
    case 0x41e700: fn_0041e700(c); return true;
    case 0x41e704: fn_0041e704(c); return true;
    case 0x41e70c: fn_0041e70c(c); return true;
    case 0x41e71f: fn_0041e71f(c); return true;
    case 0x41e72b: fn_0041e72b(c); return true;
    case 0x41e72f: fn_0041e72f(c); return true;
    case 0x41e731: fn_0041e731(c); return true;
    case 0x41e741: fn_0041e741(c); return true;
    case 0x41e758: fn_0041e758(c); return true;
    case 0x41e780: fn_0041e780(c); return true;
    case 0x41e787: fn_0041e787(c); return true;
    case 0x41e78b: fn_0041e78b(c); return true;
    case 0x41e792: fn_0041e792(c); return true;
    case 0x41e7a0: fn_0041e7a0(c); return true;
    case 0x41e7a7: fn_0041e7a7(c); return true;
    case 0x41e7ab: fn_0041e7ab(c); return true;
    case 0x41e7af: fn_0041e7af(c); return true;
    case 0x41e7c0: fn_0041e7c0(c); return true;
    case 0x41e7c7: fn_0041e7c7(c); return true;
    case 0x41e7cb: fn_0041e7cb(c); return true;
    case 0x41e7cf: fn_0041e7cf(c); return true;
    case 0x41e7e0: fn_0041e7e0(c); return true;
    case 0x41e7e7: fn_0041e7e7(c); return true;
    case 0x41e7eb: fn_0041e7eb(c); return true;
    case 0x41e7ef: fn_0041e7ef(c); return true;
    case 0x41e800: fn_0041e800(c); return true;
    case 0x41e821: fn_0041e821(c); return true;
    case 0x41e827: fn_0041e827(c); return true;
    case 0x41e82e: fn_0041e82e(c); return true;
    case 0x41e83d: fn_0041e83d(c); return true;
    case 0x41e844: fn_0041e844(c); return true;
    case 0x41e846: fn_0041e846(c); return true;
    case 0x41e848: fn_0041e848(c); return true;
    case 0x41e85a: fn_0041e85a(c); return true;
    case 0x41e86b: fn_0041e86b(c); return true;
    case 0x41e880: fn_0041e880(c); return true;
    case 0x41e8a1: fn_0041e8a1(c); return true;
    case 0x41e8a7: fn_0041e8a7(c); return true;
    case 0x41e8ae: fn_0041e8ae(c); return true;
    case 0x41e8bd: fn_0041e8bd(c); return true;
    case 0x41e8c4: fn_0041e8c4(c); return true;
    case 0x41e8c6: fn_0041e8c6(c); return true;
    case 0x41e8c8: fn_0041e8c8(c); return true;
    case 0x41e8da: fn_0041e8da(c); return true;
    case 0x41e910: fn_0041e910(c); return true;
    case 0x41e917: fn_0041e917(c); return true;
    case 0x41e920: fn_0041e920(c); return true;
    case 0x41e947: fn_0041e947(c); return true;
    case 0x41e953: fn_0041e953(c); return true;
    case 0x41e95a: fn_0041e95a(c); return true;
    case 0x41e960: fn_0041e960(c); return true;
    case 0x41e96a: fn_0041e96a(c); return true;
    case 0x41e995: fn_0041e995(c); return true;
    case 0x41e99c: fn_0041e99c(c); return true;
    case 0x41e9af: fn_0041e9af(c); return true;
    case 0x41e9b8: fn_0041e9b8(c); return true;
    case 0x41e9ba: fn_0041e9ba(c); return true;
    case 0x41e9bc: fn_0041e9bc(c); return true;
    case 0x41e9cc: fn_0041e9cc(c); return true;
    case 0x41e9e1: fn_0041e9e1(c); return true;
    case 0x41e9ea: fn_0041e9ea(c); return true;
    case 0x41ea00: fn_0041ea00(c); return true;
    case 0x41ea07: fn_0041ea07(c); return true;
    case 0x41ea0b: fn_0041ea0b(c); return true;
    case 0x41ea0f: fn_0041ea0f(c); return true;
    case 0x41ea20: fn_0041ea20(c); return true;
    case 0x41ea43: fn_0041ea43(c); return true;
    case 0x41ea48: fn_0041ea48(c); return true;
    case 0x41ea4c: fn_0041ea4c(c); return true;
    case 0x41ea62: fn_0041ea62(c); return true;
    case 0x41ea69: fn_0041ea69(c); return true;
    case 0x41ea7c: fn_0041ea7c(c); return true;
    case 0x41ea83: fn_0041ea83(c); return true;
    case 0x41ea85: fn_0041ea85(c); return true;
    case 0x41ea87: fn_0041ea87(c); return true;
    case 0x41ea9a: fn_0041ea9a(c); return true;
    case 0x41eaad: fn_0041eaad(c); return true;
    case 0x41eab2: fn_0041eab2(c); return true;
    case 0x41ead0: fn_0041ead0(c); return true;
    case 0x41ead7: fn_0041ead7(c); return true;
    case 0x41eadb: fn_0041eadb(c); return true;
    case 0x41eae1: fn_0041eae1(c); return true;
    case 0x41eaf0: fn_0041eaf0(c); return true;
    case 0x41eaf7: fn_0041eaf7(c); return true;
    case 0x41eafb: fn_0041eafb(c); return true;
    case 0x41eb06: fn_0041eb06(c); return true;
    case 0x41eb0f: fn_0041eb0f(c); return true;
    case 0x41eb15: fn_0041eb15(c); return true;
    case 0x41eb20: fn_0041eb20(c); return true;
    case 0x41eb27: fn_0041eb27(c); return true;
    case 0x41eb2b: fn_0041eb2b(c); return true;
    case 0x41eb32: fn_0041eb32(c); return true;
    case 0x41eb40: fn_0041eb40(c); return true;
    case 0x41eb47: fn_0041eb47(c); return true;
    case 0x41eb4b: fn_0041eb4b(c); return true;
    case 0x41eb4f: fn_0041eb4f(c); return true;
    case 0x41eb60: fn_0041eb60(c); return true;
    case 0x41eb6a: fn_0041eb6a(c); return true;
    case 0x41eb6e: fn_0041eb6e(c); return true;
    case 0x41eb73: fn_0041eb73(c); return true;
    case 0x41eb80: fn_0041eb80(c); return true;
    case 0x41eba4: fn_0041eba4(c); return true;
    case 0x41eba9: fn_0041eba9(c); return true;
    case 0x41ebaf: fn_0041ebaf(c); return true;
    case 0x41ebb6: fn_0041ebb6(c); return true;
    case 0x41ebc5: fn_0041ebc5(c); return true;
    case 0x41ebcc: fn_0041ebcc(c); return true;
    case 0x41ebce: fn_0041ebce(c); return true;
    case 0x41ebd0: fn_0041ebd0(c); return true;
    case 0x41ebe2: fn_0041ebe2(c); return true;
    case 0x41ebf9: fn_0041ebf9(c); return true;
    case 0x41ebfe: fn_0041ebfe(c); return true;
    case 0x41ec20: fn_0041ec20(c); return true;
    case 0x41ec2a: fn_0041ec2a(c); return true;
    case 0x41ec2e: fn_0041ec2e(c); return true;
    case 0x41ec33: fn_0041ec33(c); return true;
    case 0x41ec40: fn_0041ec40(c); return true;
    case 0x41ec4a: fn_0041ec4a(c); return true;
    case 0x41ec4e: fn_0041ec4e(c); return true;
    case 0x41ec57: fn_0041ec57(c); return true;
    case 0x41ec60: fn_0041ec60(c); return true;
    case 0x41ec67: fn_0041ec67(c); return true;
    case 0x41ec6b: fn_0041ec6b(c); return true;
    case 0x41ec6f: fn_0041ec6f(c); return true;
    case 0x41ec80: fn_0041ec80(c); return true;
    case 0x41eca3: fn_0041eca3(c); return true;
    case 0x41eca8: fn_0041eca8(c); return true;
    case 0x41ecac: fn_0041ecac(c); return true;
    case 0x41ecc2: fn_0041ecc2(c); return true;
    case 0x41ecc9: fn_0041ecc9(c); return true;
    case 0x41ecdc: fn_0041ecdc(c); return true;
    case 0x41ece3: fn_0041ece3(c); return true;
    case 0x41ece5: fn_0041ece5(c); return true;
    case 0x41ece7: fn_0041ece7(c); return true;
    case 0x41ecfa: fn_0041ecfa(c); return true;
    case 0x41ed0d: fn_0041ed0d(c); return true;
    case 0x41ed12: fn_0041ed12(c); return true;
    case 0x41ed30: fn_0041ed30(c); return true;
    case 0x41ed37: fn_0041ed37(c); return true;
    case 0x41ed3b: fn_0041ed3b(c); return true;
    case 0x41ed3f: fn_0041ed3f(c); return true;
    case 0x41ed50: fn_0041ed50(c); return true;
    case 0x41ed73: fn_0041ed73(c); return true;
    case 0x41ed78: fn_0041ed78(c); return true;
    case 0x41ed7c: fn_0041ed7c(c); return true;
    case 0x41ed92: fn_0041ed92(c); return true;
    case 0x41ed99: fn_0041ed99(c); return true;
    case 0x41edac: fn_0041edac(c); return true;
    case 0x41edb3: fn_0041edb3(c); return true;
    case 0x41edb5: fn_0041edb5(c); return true;
    case 0x41edb7: fn_0041edb7(c); return true;
    case 0x41edca: fn_0041edca(c); return true;
    case 0x41eddd: fn_0041eddd(c); return true;
    case 0x41ede2: fn_0041ede2(c); return true;
    case 0x41ee00: fn_0041ee00(c); return true;
    case 0x41ee07: fn_0041ee07(c); return true;
    case 0x41ee0b: fn_0041ee0b(c); return true;
    case 0x41ee0f: fn_0041ee0f(c); return true;
    case 0x41ee20: fn_0041ee20(c); return true;
    case 0x41ee43: fn_0041ee43(c); return true;
    case 0x41ee48: fn_0041ee48(c); return true;
    case 0x41ee4c: fn_0041ee4c(c); return true;
    case 0x41ee62: fn_0041ee62(c); return true;
    case 0x41ee69: fn_0041ee69(c); return true;
    case 0x41ee7c: fn_0041ee7c(c); return true;
    case 0x41ee83: fn_0041ee83(c); return true;
    case 0x41ee85: fn_0041ee85(c); return true;
    case 0x41ee87: fn_0041ee87(c); return true;
    case 0x41ee9a: fn_0041ee9a(c); return true;
    case 0x41eead: fn_0041eead(c); return true;
    case 0x41eeb2: fn_0041eeb2(c); return true;
    case 0x41eed0: fn_0041eed0(c); return true;
    case 0x41eed7: fn_0041eed7(c); return true;
    case 0x41eedb: fn_0041eedb(c); return true;
    case 0x41eedf: fn_0041eedf(c); return true;
    case 0x41eef0: fn_0041eef0(c); return true;
    case 0x41ef13: fn_0041ef13(c); return true;
    case 0x41ef18: fn_0041ef18(c); return true;
    case 0x41ef1c: fn_0041ef1c(c); return true;
    case 0x41ef32: fn_0041ef32(c); return true;
    case 0x41ef39: fn_0041ef39(c); return true;
    case 0x41ef4c: fn_0041ef4c(c); return true;
    case 0x41ef53: fn_0041ef53(c); return true;
    case 0x41ef55: fn_0041ef55(c); return true;
    case 0x41ef57: fn_0041ef57(c); return true;
    case 0x41ef6a: fn_0041ef6a(c); return true;
    case 0x41ef7d: fn_0041ef7d(c); return true;
    case 0x41ef82: fn_0041ef82(c); return true;
    case 0x41efa0: fn_0041efa0(c); return true;
    case 0x41efa7: fn_0041efa7(c); return true;
    case 0x41efab: fn_0041efab(c); return true;
    case 0x41efaf: fn_0041efaf(c); return true;
    case 0x41efc0: fn_0041efc0(c); return true;
    case 0x41efe3: fn_0041efe3(c); return true;
    case 0x41efe8: fn_0041efe8(c); return true;
    case 0x41efec: fn_0041efec(c); return true;
    case 0x41f002: fn_0041f002(c); return true;
    case 0x41f009: fn_0041f009(c); return true;
    case 0x41f01c: fn_0041f01c(c); return true;
    case 0x41f023: fn_0041f023(c); return true;
    case 0x41f025: fn_0041f025(c); return true;
    case 0x41f027: fn_0041f027(c); return true;
    case 0x41f03a: fn_0041f03a(c); return true;
    case 0x41f04d: fn_0041f04d(c); return true;
    case 0x41f052: fn_0041f052(c); return true;
    case 0x41f070: fn_0041f070(c); return true;
    case 0x41f090: fn_0041f090(c); return true;
    case 0x41f094: fn_0041f094(c); return true;
    case 0x41f0ad: fn_0041f0ad(c); return true;
    case 0x41f0b4: fn_0041f0b4(c); return true;
    case 0x41f0c7: fn_0041f0c7(c); return true;
    case 0x41f0d3: fn_0041f0d3(c); return true;
    case 0x41f0d5: fn_0041f0d5(c); return true;
    case 0x41f0d7: fn_0041f0d7(c); return true;
    case 0x41f0e7: fn_0041f0e7(c); return true;
    case 0x41f100: fn_0041f100(c); return true;
    case 0x41f107: fn_0041f107(c); return true;
    case 0x41f110: fn_0041f110(c); return true;
    case 0x41f120: fn_0041f120(c); return true;
    case 0x41f140: fn_0041f140(c); return true;
    case 0x41f148: fn_0041f148(c); return true;
    case 0x41f14f: fn_0041f14f(c); return true;
    case 0x41f162: fn_0041f162(c); return true;
    case 0x41f169: fn_0041f169(c); return true;
    case 0x41f16b: fn_0041f16b(c); return true;
    case 0x41f16d: fn_0041f16d(c); return true;
    case 0x41f17d: fn_0041f17d(c); return true;
    case 0x41f18f: fn_0041f18f(c); return true;
    case 0x41f198: fn_0041f198(c); return true;
    case 0x41f1b0: fn_0041f1b0(c); return true;
    case 0x41f1b7: fn_0041f1b7(c); return true;
    case 0x41f1bb: fn_0041f1bb(c); return true;
    case 0x41f1bf: fn_0041f1bf(c); return true;
    case 0x41f1d0: fn_0041f1d0(c); return true;
    case 0x41f1f3: fn_0041f1f3(c); return true;
    case 0x41f1f8: fn_0041f1f8(c); return true;
    case 0x41f1fc: fn_0041f1fc(c); return true;
    case 0x41f212: fn_0041f212(c); return true;
    case 0x41f219: fn_0041f219(c); return true;
    case 0x41f22c: fn_0041f22c(c); return true;
    case 0x41f233: fn_0041f233(c); return true;
    case 0x41f235: fn_0041f235(c); return true;
    case 0x41f237: fn_0041f237(c); return true;
    case 0x41f24a: fn_0041f24a(c); return true;
    case 0x41f25d: fn_0041f25d(c); return true;
    case 0x41f262: fn_0041f262(c); return true;
    case 0x41f280: fn_0041f280(c); return true;
    case 0x41f287: fn_0041f287(c); return true;
    case 0x41f28b: fn_0041f28b(c); return true;
    case 0x41f28f: fn_0041f28f(c); return true;
    case 0x41f2a0: fn_0041f2a0(c); return true;
    case 0x41f2c4: fn_0041f2c4(c); return true;
    case 0x41f2c9: fn_0041f2c9(c); return true;
    case 0x41f2cf: fn_0041f2cf(c); return true;
    case 0x41f2d6: fn_0041f2d6(c); return true;
    case 0x41f2dc: fn_0041f2dc(c); return true;
    case 0x41f2f3: fn_0041f2f3(c); return true;
    case 0x41f2fa: fn_0041f2fa(c); return true;
    case 0x41f30d: fn_0041f30d(c); return true;
    case 0x41f314: fn_0041f314(c); return true;
    case 0x41f316: fn_0041f316(c); return true;
    case 0x41f318: fn_0041f318(c); return true;
    case 0x41f32b: fn_0041f32b(c); return true;
    case 0x41f33f: fn_0041f33f(c); return true;
    case 0x41f344: fn_0041f344(c); return true;
    case 0x41f360: fn_0041f360(c); return true;
    case 0x41f367: fn_0041f367(c); return true;
    case 0x41f36b: fn_0041f36b(c); return true;
    case 0x41f36f: fn_0041f36f(c); return true;
    case 0x41f380: fn_0041f380(c); return true;
    case 0x41f3ae: fn_0041f3ae(c); return true;
    case 0x41f3b3: fn_0041f3b3(c); return true;
    case 0x41f3b7: fn_0041f3b7(c); return true;
    case 0x41f3d0: fn_0041f3d0(c); return true;
    case 0x41f3d7: fn_0041f3d7(c); return true;
    case 0x41f3ea: fn_0041f3ea(c); return true;
    case 0x41f3f1: fn_0041f3f1(c); return true;
    case 0x41f3f3: fn_0041f3f3(c); return true;
    case 0x41f3f5: fn_0041f3f5(c); return true;
    case 0x41f40c: fn_0041f40c(c); return true;
    case 0x41f41e: fn_0041f41e(c); return true;
    case 0x41f423: fn_0041f423(c); return true;
    case 0x41f440: fn_0041f440(c); return true;
    case 0x41f447: fn_0041f447(c); return true;
    case 0x41f44b: fn_0041f44b(c); return true;
    case 0x41f44f: fn_0041f44f(c); return true;
    case 0x41f460: fn_0041f460(c); return true;
    case 0x41f483: fn_0041f483(c); return true;
    case 0x41f488: fn_0041f488(c); return true;
    case 0x41f48c: fn_0041f48c(c); return true;
    case 0x41f4a2: fn_0041f4a2(c); return true;
    case 0x41f4a9: fn_0041f4a9(c); return true;
    case 0x41f4bc: fn_0041f4bc(c); return true;
    case 0x41f4c3: fn_0041f4c3(c); return true;
    case 0x41f4c5: fn_0041f4c5(c); return true;
    case 0x41f4c7: fn_0041f4c7(c); return true;
    case 0x41f4da: fn_0041f4da(c); return true;
    case 0x41f4ed: fn_0041f4ed(c); return true;
    case 0x41f4f2: fn_0041f4f2(c); return true;
    case 0x41f510: fn_0041f510(c); return true;
    case 0x41f531: fn_0041f531(c); return true;
    case 0x41f537: fn_0041f537(c); return true;
    case 0x41f53e: fn_0041f53e(c); return true;
    case 0x41f54d: fn_0041f54d(c); return true;
    case 0x41f554: fn_0041f554(c); return true;
    case 0x41f556: fn_0041f556(c); return true;
    case 0x41f558: fn_0041f558(c); return true;
    case 0x41f56a: fn_0041f56a(c); return true;
    case 0x41f576: fn_0041f576(c); return true;
    case 0x41f590: fn_0041f590(c); return true;
    case 0x41f597: fn_0041f597(c); return true;
    case 0x41f59b: fn_0041f59b(c); return true;
    case 0x41f5a2: fn_0041f5a2(c); return true;
    case 0x41f5b0: fn_0041f5b0(c); return true;
    case 0x41f5b7: fn_0041f5b7(c); return true;
    case 0x41f5bb: fn_0041f5bb(c); return true;
    case 0x41f5c2: fn_0041f5c2(c); return true;
    case 0x41f5d0: fn_0041f5d0(c); return true;
    case 0x41f5da: fn_0041f5da(c); return true;
    case 0x41f5de: fn_0041f5de(c); return true;
    case 0x41f5e6: fn_0041f5e6(c); return true;
    case 0x41f5f0: fn_0041f5f0(c); return true;
    case 0x41f5f7: fn_0041f5f7(c); return true;
    case 0x41f600: fn_0041f600(c); return true;
    case 0x41f60a: fn_0041f60a(c); return true;
    case 0x41f60e: fn_0041f60e(c); return true;
    case 0x41f617: fn_0041f617(c); return true;
    case 0x41f620: fn_0041f620(c); return true;
    case 0x41f641: fn_0041f641(c); return true;
    case 0x41f647: fn_0041f647(c); return true;
    case 0x41f64e: fn_0041f64e(c); return true;
    case 0x41f65d: fn_0041f65d(c); return true;
    case 0x41f664: fn_0041f664(c); return true;
    case 0x41f666: fn_0041f666(c); return true;
    case 0x41f668: fn_0041f668(c); return true;
    case 0x41f67a: fn_0041f67a(c); return true;
    case 0x41f6b0: fn_0041f6b0(c); return true;
    case 0x41f6b7: fn_0041f6b7(c); return true;
    case 0x41f6c0: fn_0041f6c0(c); return true;
    case 0x41f6c7: fn_0041f6c7(c); return true;
    case 0x41f6cb: fn_0041f6cb(c); return true;
    case 0x41f6cf: fn_0041f6cf(c); return true;
    case 0x41f6e0: fn_0041f6e0(c); return true;
    case 0x41f6e7: fn_0041f6e7(c); return true;
    case 0x41f6f0: fn_0041f6f0(c); return true;
    case 0x41f711: fn_0041f711(c); return true;
    case 0x41f717: fn_0041f717(c); return true;
    case 0x41f71e: fn_0041f71e(c); return true;
    case 0x41f72d: fn_0041f72d(c); return true;
    case 0x41f734: fn_0041f734(c); return true;
    case 0x41f736: fn_0041f736(c); return true;
    case 0x41f738: fn_0041f738(c); return true;
    case 0x41f74a: fn_0041f74a(c); return true;
    case 0x41f758: fn_0041f758(c); return true;
    case 0x41f75f: fn_0041f75f(c); return true;
    case 0x41f76f: fn_0041f76f(c); return true;
    case 0x41f789: fn_0041f789(c); return true;
    case 0x41f7a3: fn_0041f7a3(c); return true;
    case 0x41f7c0: fn_0041f7c0(c); return true;
    case 0x41f7e1: fn_0041f7e1(c); return true;
    case 0x41f7e7: fn_0041f7e7(c); return true;
    case 0x41f7ee: fn_0041f7ee(c); return true;
    case 0x41f7fd: fn_0041f7fd(c); return true;
    case 0x41f804: fn_0041f804(c); return true;
    case 0x41f806: fn_0041f806(c); return true;
    case 0x41f808: fn_0041f808(c); return true;
    case 0x41f81a: fn_0041f81a(c); return true;
    case 0x41f828: fn_0041f828(c); return true;
    case 0x41f82f: fn_0041f82f(c); return true;
    case 0x41f83f: fn_0041f83f(c); return true;
    case 0x41f859: fn_0041f859(c); return true;
    case 0x41f873: fn_0041f873(c); return true;
    case 0x41f890: fn_0041f890(c); return true;
    case 0x41f897: fn_0041f897(c); return true;
    case 0x41f89b: fn_0041f89b(c); return true;
    case 0x41f89f: fn_0041f89f(c); return true;
    case 0x41f8b0: fn_0041f8b0(c); return true;
    case 0x41f8d1: fn_0041f8d1(c); return true;
    case 0x41f8d7: fn_0041f8d7(c); return true;
    case 0x41f8de: fn_0041f8de(c); return true;
    case 0x41f8ed: fn_0041f8ed(c); return true;
    case 0x41f8f4: fn_0041f8f4(c); return true;
    case 0x41f8f6: fn_0041f8f6(c); return true;
    case 0x41f8f8: fn_0041f8f8(c); return true;
    case 0x41f90a: fn_0041f90a(c); return true;
    case 0x41f918: fn_0041f918(c); return true;
    case 0x41f91f: fn_0041f91f(c); return true;
    case 0x41f92f: fn_0041f92f(c); return true;
    case 0x41f949: fn_0041f949(c); return true;
    case 0x41f963: fn_0041f963(c); return true;
    case 0x41f980: fn_0041f980(c); return true;
    case 0x41f987: fn_0041f987(c); return true;
    case 0x41f98b: fn_0041f98b(c); return true;
    case 0x41f98f: fn_0041f98f(c); return true;
    case 0x41f9a0: fn_0041f9a0(c); return true;
    case 0x41f9a7: fn_0041f9a7(c); return true;
    case 0x41f9b0: fn_0041f9b0(c); return true;
    case 0x41f9b8: fn_0041f9b8(c); return true;
    case 0x41f9be: fn_0041f9be(c); return true;
    case 0x41f9c5: fn_0041f9c5(c); return true;
    case 0x41f9d0: fn_0041f9d0(c); return true;
    case 0x41f9de: fn_0041f9de(c); return true;
    case 0x41f9f2: fn_0041f9f2(c); return true;
    case 0x41fa00: fn_0041fa00(c); return true;
    case 0x41fa0b: fn_0041fa0b(c); return true;
    case 0x41fa13: fn_0041fa13(c); return true;
    case 0x41fa17: fn_0041fa17(c); return true;
    case 0x41fa24: fn_0041fa24(c); return true;
    case 0x41fa2d: fn_0041fa2d(c); return true;
    case 0x41fa31: fn_0041fa31(c); return true;
    case 0x41fa36: fn_0041fa36(c); return true;
    case 0x41fa38: fn_0041fa38(c); return true;
    case 0x41fa3f: fn_0041fa3f(c); return true;
    case 0x41fa48: fn_0041fa48(c); return true;
    case 0x41fa5f: fn_0041fa5f(c); return true;
    case 0x41fa65: fn_0041fa65(c); return true;
    case 0x41fa6c: fn_0041fa6c(c); return true;
    case 0x41fa77: fn_0041fa77(c); return true;
    case 0x41fa7d: fn_0041fa7d(c); return true;
    case 0x41fa80: fn_0041fa80(c); return true;
    case 0x41fa90: fn_0041fa90(c); return true;
    case 0x41fab0: fn_0041fab0(c); return true;
    case 0x41fab4: fn_0041fab4(c); return true;
    case 0x41fabb: fn_0041fabb(c); return true;
    case 0x41face: fn_0041face(c); return true;
    case 0x41fada: fn_0041fada(c); return true;
    case 0x41fadc: fn_0041fadc(c); return true;
    case 0x41fade: fn_0041fade(c); return true;
    case 0x41faee: fn_0041faee(c); return true;
    case 0x41fb00: fn_0041fb00(c); return true;
    case 0x41fb20: fn_0041fb20(c); return true;
    case 0x41fb2b: fn_0041fb2b(c); return true;
    case 0x41fb2f: fn_0041fb2f(c); return true;
    case 0x41fb34: fn_0041fb34(c); return true;
    case 0x41fb40: fn_0041fb40(c); return true;
    case 0x41fb47: fn_0041fb47(c); return true;
    case 0x41fb50: fn_0041fb50(c); return true;
    case 0x41fb70: fn_0041fb70(c); return true;
    case 0x41fb74: fn_0041fb74(c); return true;
    case 0x41fb7b: fn_0041fb7b(c); return true;
    case 0x41fb8e: fn_0041fb8e(c); return true;
    case 0x41fb9a: fn_0041fb9a(c); return true;
    case 0x41fb9c: fn_0041fb9c(c); return true;
    case 0x41fb9e: fn_0041fb9e(c); return true;
    case 0x41fbae: fn_0041fbae(c); return true;
    case 0x41fbc0: fn_0041fbc0(c); return true;
    case 0x41fbe0: fn_0041fbe0(c); return true;
    case 0x41fbe7: fn_0041fbe7(c); return true;
    case 0x41fbf0: fn_0041fbf0(c); return true;
    case 0x41fc10: fn_0041fc10(c); return true;
    case 0x41fc14: fn_0041fc14(c); return true;
    case 0x41fc1b: fn_0041fc1b(c); return true;
    case 0x41fc2e: fn_0041fc2e(c); return true;
    case 0x41fc3a: fn_0041fc3a(c); return true;
    case 0x41fc3c: fn_0041fc3c(c); return true;
    case 0x41fc3e: fn_0041fc3e(c); return true;
    case 0x41fc4e: fn_0041fc4e(c); return true;
    case 0x41fc60: fn_0041fc60(c); return true;
    case 0x41fc80: fn_0041fc80(c); return true;
    case 0x41fc90: fn_0041fc90(c); return true;
    case 0x41fc94: fn_0041fc94(c); return true;
    case 0x41fc99: fn_0041fc99(c); return true;
    case 0x41fca0: fn_0041fca0(c); return true;
    case 0x41fcb0: fn_0041fcb0(c); return true;
    case 0x41fcc0: fn_0041fcc0(c); return true;
    case 0x41fcd0: fn_0041fcd0(c); return true;
    case 0x41fcdc: fn_0041fcdc(c); return true;
    case 0x41fce0: fn_0041fce0(c); return true;
    case 0x41fce8: fn_0041fce8(c); return true;
    case 0x41fcee: fn_0041fcee(c); return true;
    case 0x41fcf6: fn_0041fcf6(c); return true;
    case 0x41fcfe: fn_0041fcfe(c); return true;
    case 0x41fd00: fn_0041fd00(c); return true;
    case 0x41fd07: fn_0041fd07(c); return true;
    case 0x41fd14: fn_0041fd14(c); return true;
    case 0x41fd1c: fn_0041fd1c(c); return true;
    case 0x41fd21: fn_0041fd21(c); return true;
    case 0x41fd31: fn_0041fd31(c); return true;
    case 0x41fd48: fn_0041fd48(c); return true;
    case 0x41fd4c: fn_0041fd4c(c); return true;
    case 0x41fd51: fn_0041fd51(c); return true;
    case 0x41fd5c: fn_0041fd5c(c); return true;
    case 0x41fd66: fn_0041fd66(c); return true;
    case 0x41fd67: fn_0041fd67(c); return true;
    case 0x41fd70: fn_0041fd70(c); return true;
    case 0x41fd90: fn_0041fd90(c); return true;
    case 0x41fd9d: fn_0041fd9d(c); return true;
    case 0x41fda0: fn_0041fda0(c); return true;
    case 0x41fdbb: fn_0041fdbb(c); return true;
    case 0x41fdc8: fn_0041fdc8(c); return true;
    case 0x41fdd0: fn_0041fdd0(c); return true;
    case 0x41fde0: fn_0041fde0(c); return true;
    case 0x41fdee: fn_0041fdee(c); return true;
    case 0x41fe07: fn_0041fe07(c); return true;
    case 0x41fe0f: fn_0041fe0f(c); return true;
    case 0x41fe34: fn_0041fe34(c); return true;
    case 0x41fe3d: fn_0041fe3d(c); return true;
    case 0x41fe41: fn_0041fe41(c); return true;
    case 0x41fe52: fn_0041fe52(c); return true;
    case 0x41fe5a: fn_0041fe5a(c); return true;
    case 0x41fe62: fn_0041fe62(c); return true;
    case 0x41fe67: fn_0041fe67(c); return true;
    case 0x41fe71: fn_0041fe71(c); return true;
    case 0x41fe7c: fn_0041fe7c(c); return true;
    case 0x41fe81: fn_0041fe81(c); return true;
    case 0x41fe9c: fn_0041fe9c(c); return true;
    case 0x41fea4: fn_0041fea4(c); return true;
    case 0x41febf: fn_0041febf(c); return true;
    case 0x41fec7: fn_0041fec7(c); return true;
    case 0x41fedf: fn_0041fedf(c); return true;
    case 0x41fee7: fn_0041fee7(c); return true;
    case 0x41ff00: fn_0041ff00(c); return true;
    case 0x41ff08: fn_0041ff08(c); return true;
    case 0x41ff10: fn_0041ff10(c); return true;
    case 0x41ff25: fn_0041ff25(c); return true;
    case 0x41ff2d: fn_0041ff2d(c); return true;
    case 0x41ff46: fn_0041ff46(c); return true;
    case 0x41ff4e: fn_0041ff4e(c); return true;
    case 0x41ff66: fn_0041ff66(c); return true;
    case 0x41ff6e: fn_0041ff6e(c); return true;
    case 0x41ff86: fn_0041ff86(c); return true;
    case 0x41ff8e: fn_0041ff8e(c); return true;
    case 0x41ff9e: fn_0041ff9e(c); return true;
    case 0x41ffa6: fn_0041ffa6(c); return true;
    case 0x41ffc1: fn_0041ffc1(c); return true;
    case 0x41ffc9: fn_0041ffc9(c); return true;
    case 0x41ffd2: fn_0041ffd2(c); return true;
    case 0x41ffd6: fn_0041ffd6(c); return true;
    case 0x41ffda: fn_0041ffda(c); return true;
    case 0x41ffdd: fn_0041ffdd(c); return true;
    case 0x41fff2: fn_0041fff2(c); return true;
    case 0x41fffa: fn_0041fffa(c); return true;
    default: return false;
    }
}
