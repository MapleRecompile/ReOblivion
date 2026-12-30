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
__attribute__((noinline)) void fn_004d4f77(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004d4f77 MOV EDX,dword ptr [ESI] */
    c->r[7] = rd32((c->r[6] + 0x40u));  /* 004d4f79 MOV EDI,dword ptr [ESI + 0x40] */
    c->r[1] = c->r[6];  /* 004d4f7c MOV ECX,ESI */
    {   /* 004d4f7e CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d4f84u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d4f7eu; recomp_jump(c, 0x4d4f84u); return;
}
__attribute__((noinline)) void fn_004d4f84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 004d4f84 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 004d4f87 MOV EDX,dword ptr [ESI] */
    c->r[3] = c->r[0];  /* 004d4f89 MOV EBX,EAX */
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 004d4f8b MOV EAX,dword ptr [ESI + 0x40] */
    c->r[5] = rd32((c->r[0] + 0xcu));  /* 004d4f8e MOV EBP,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 004d4f91 MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = c->r[6];  /* 004d4f95 MOV ECX,ESI */
    {   /* 004d4f97 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d4f9du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d4f97u; recomp_jump(c, 0x4d4f9du); return;
}
__attribute__((noinline)) void fn_004d4f9d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004d4f9d MOV EAX,dword ptr [EAX + 0xc] */
    c->r[2] = rd32(c->r[7]);  /* 004d4fa0 MOV EDX,dword ptr [EDI] */
    {   /* 004d4fa2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004d4fa3 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004d4fa5 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 004d4fa9 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d4fafu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d4fa9u; recomp_jump(c, 0x4d4fafu); return;
}
__attribute__((noinline)) void fn_004d4faf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 004d4faf MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[3]);  /* 004d4fb3 MOV EDX,dword ptr [EBX] */
    {   /* 004d4fb5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 004d4fb6 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 004d4fba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d4fbb PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d4fc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004d4fc1 MOV ECX,EBX */
    {   /* 004d4fc3 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d4fc9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d4fc3u; recomp_jump(c, 0x4d4fc9u); return;
}
__attribute__((noinline)) void fn_004d4fc9(X86 *RECOMP_CTX c) {
    {   /* 004d4fc9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d4fca PUSH 0xa02f10 */
        uint32_t v_ = 0xa02f10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d4fcf CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d4fd4u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4d4fcfu; recomp_jump(c, 0x4d4fd4u); return;
}
__attribute__((noinline)) void fn_004d4fd4(X86 *RECOMP_CTX c) {
    {   /* 004d4fd4 ADD ESP,0x1c */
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
    c->eip = 0x4d4fd7u; recomp_jump(c, 0x4d5094u); return;  /* 004d4fd7 JMP 0x4d5094 */
}
__attribute__((noinline)) void fn_004d4fdc(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x40u));  /* 004d4fdc MOV EBX,dword ptr [ESI + 0x40] */
    {   /* 004d4fdf TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 004d4fe1 MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x4d4fe3u; recomp_jump(c, 0x4d505bu); return; }  /* 004d4fe3 JE 0x4d505b */
    c->eip = 0x4d4fe3u; recomp_jump(c, 0x4d4fe5u); return;
}
__attribute__((noinline)) void fn_004d4fe5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004d4fe5 MOV EAX,dword ptr [ESI] */
    {   /* 004d4fe7 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d4fedu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d4fe7u; recomp_jump(c, 0x4d4fedu); return;
}
__attribute__((noinline)) void fn_004d4fed(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x40u));  /* 004d4fed MOV EDI,dword ptr [ESI + 0x40] */
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 004d4ff0 MOV ECX,dword ptr [EDI + 0xc] */
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 004d4ff3 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[5] = c->r[0];  /* 004d4ff6 MOV EBP,EAX */
    c->r[0] = rd32(c->r[6]);  /* 004d4ff8 MOV EAX,dword ptr [ESI] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 004d4ffa MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = c->r[6];  /* 004d4ffe MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004d5000 MOV dword ptr [ESP + 0x14],EDX */
    {   /* 004d5004 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d500au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d5004u; recomp_jump(c, 0x4d500au); return;
}
__attribute__((noinline)) void fn_004d500a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 004d500a MOV ECX,dword ptr [EAX + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 004d500d MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 004d5011 MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 004d5015 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004d5016 MOV ECX,EDI */
    {   /* 004d5018 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d501du);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4d5018u; recomp_jump(c, 0x4d501du); return;
}
__attribute__((noinline)) void fn_004d501d(X86 *RECOMP_CTX c) {
    {   /* 004d501d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004d501e MOV ECX,EDI */
    {   /* 004d5020 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5025u);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4d5020u; recomp_jump(c, 0x4d5025u); return;
}
__attribute__((noinline)) void fn_004d5025(X86 *RECOMP_CTX c) {
    {   /* 004d5025 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[3]);  /* 004d5026 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 004d5028 MOV ECX,EBX */
    {   /* 004d502a CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d5030u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d502au; recomp_jump(c, 0x4d5030u); return;
}
__attribute__((noinline)) void fn_004d5030(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 004d5030 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 004d5034 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 004d5038 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[5]);  /* 004d5039 MOV EAX,dword ptr [EBP] */
    {   /* 004d503c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d503d PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5042 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004d5043 MOV ECX,EBP */
    {   /* 004d5045 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d504bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d5045u; recomp_jump(c, 0x4d504bu); return;
}
__attribute__((noinline)) void fn_004d504b(X86 *RECOMP_CTX c) {
    {   /* 004d504b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d504c PUSH 0xa02e70 */
        uint32_t v_ = 0xa02e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5051 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5056u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4d5051u; recomp_jump(c, 0x4d5056u); return;
}
__attribute__((noinline)) void fn_004d5056(X86 *RECOMP_CTX c) {
    {   /* 004d5056 ADD ESP,0x24 */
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
    c->eip = 0x4d5059u; recomp_jump(c, 0x4d5094u); return;  /* 004d5059 JMP 0x4d5094 */
}
__attribute__((noinline)) void fn_004d505b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004d505b MOV EDX,dword ptr [ESI] */
    {   /* 004d505d CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d5063u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d505du; recomp_jump(c, 0x4d5063u); return;
}
__attribute__((noinline)) void fn_004d5063(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0xcu));  /* 004d5063 MOV EBX,dword ptr [ESI + 0xc] */
    c->r[7] = c->r[0];  /* 004d5066 MOV EDI,EAX */
    c->r[0] = rd32(c->r[6]);  /* 004d5068 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004d506a MOV ECX,ESI */
    {   /* 004d506c CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d5072u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d506cu; recomp_jump(c, 0x4d5072u); return;
}
__attribute__((noinline)) void fn_004d5072(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004d5072 MOV EAX,dword ptr [EAX + 0xc] */
    c->r[2] = rd32(c->r[7]);  /* 004d5075 MOV EDX,dword ptr [EDI] */
    {   /* 004d5077 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5078 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d507d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004d507e MOV ECX,EDI */
    {   /* 004d5080 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d5086u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d5080u; recomp_jump(c, 0x4d5086u); return;
}
__attribute__((noinline)) void fn_004d5086(X86 *RECOMP_CTX c) {
    {   /* 004d5086 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5087 PUSH 0xa02de0 */
        uint32_t v_ = 0xa02de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d508c CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5091u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4d508cu; recomp_jump(c, 0x4d5091u); return;
}
__attribute__((noinline)) void fn_004d5091(X86 *RECOMP_CTX c) {
    {   /* 004d5091 ADD ESP,0x14 */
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
    c->eip = 0x4d5091u; recomp_jump(c, 0x4d5094u); return;
}
__attribute__((noinline)) void fn_004d5094(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004d5094 MOV ECX,ESI */
    {   /* 004d5096 CALL 0x4cd8b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d509bu);
        recomp_call(c, 0x4cd8b0u);
    }
    c->eip = 0x4d5096u; recomp_jump(c, 0x4d509bu); return;
}
__attribute__((noinline)) void fn_004d509b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004d509b MOV ECX,ESI */
    {   /* 004d509d CALL 0x4cd4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d50a2u);
        recomp_call(c, 0x4cd4d0u);
    }
    c->eip = 0x4d509du; recomp_jump(c, 0x4d50a2u); return;
}
__attribute__((noinline)) void fn_004d50a2(X86 *RECOMP_CTX c) {
    {   /* 004d50a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d50a4u; recomp_jump(c, 0x4d50d6u); return; }  /* 004d50a4 JE 0x4d50d6 */
    c->eip = 0x4d50a4u; recomp_jump(c, 0x4d50a6u); return;
}
__attribute__((noinline)) void fn_004d50a6(X86 *RECOMP_CTX c) {
    {   /* 004d50a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d50a7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d50a8 CALL 0x47f440 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d50adu);
        recomp_call(c, 0x47f440u);
    }
    c->eip = 0x4d50a8u; recomp_jump(c, 0x4d50adu); return;
}
__attribute__((noinline)) void fn_004d50ad(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004d50ad MOV EDI,EAX */
    {   /* 004d50af ADD ESP,0x8 */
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
    c->r[1] = c->r[7];  /* 004d50b2 MOV ECX,EDI */
    {   /* 004d50b4 CALL 0x483cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d50b9u);
        recomp_call(c, 0x483cc0u);
    }
    c->eip = 0x4d50b4u; recomp_jump(c, 0x4d50b9u); return;
}
__attribute__((noinline)) void fn_004d50b9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004d50b9 MOV ECX,EDI */
    {   /* 004d50bb CALL 0x483f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d50c0u);
        recomp_call(c, 0x483f00u);
    }
    c->eip = 0x4d50bbu; recomp_jump(c, 0x4d50c0u); return;
}
__attribute__((noinline)) void fn_004d50c0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 004d50c0 MOV EDI,dword ptr [EDI] */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 004d50c2 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 004d50c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d50c7u; recomp_jump(c, 0x4d50d6u); return; }  /* 004d50c7 JNE 0x4d50d6 */
    c->eip = 0x4d50c7u; recomp_jump(c, 0x4d50c9u); return;
}
__attribute__((noinline)) void fn_004d50c9(X86 *RECOMP_CTX c) {
    {   /* 004d50c9 CMP dword ptr [EDI],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x4d50ccu; recomp_jump(c, 0x4d50d6u); return; }  /* 004d50cc JNE 0x4d50d6 */
    c->eip = 0x4d50ccu; recomp_jump(c, 0x4d50ceu); return;
}
__attribute__((noinline)) void fn_004d50ce(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 004d50ce LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 004d50d1 CALL 0x41dfc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d50d6u);
        recomp_call(c, 0x41dfc0u);
    }
    c->eip = 0x4d50d1u; recomp_jump(c, 0x4d50d6u); return;
}
__attribute__((noinline)) void fn_004d50d6(X86 *RECOMP_CTX c) {
    {   /* 004d50d6 AND dword ptr [ESI + 0x8],0xffdfffff */
        uint32_t ad_ = (c->r[6] + 0x8u);
        uint32_t r_ = (rd32(ad_) & 0xffdfffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4d50d6u; recomp_jump(c, 0x4d50ddu); return;
}
__attribute__((noinline)) void fn_004d50dd(X86 *RECOMP_CTX c) {
    {   /* 004d50dd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d50de POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004d50df POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004d50e0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 004d50e1 MOV ESP,EBP */
    {   /* 004d50e3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004d50e4 RET */
}
__attribute__((noinline)) void fn_004d50f0(X86 *RECOMP_CTX c) {
    {   /* 004d50f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d50f1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d50f2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d50f3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d50f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004d50f5 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004d50f9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 004d50fb MOV AL,byte ptr [EDI + 0x4] */
    c->r[5] = c->r[1];  /* 004d50fe MOV EBP,ECX */
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 004d5100 MOV byte ptr [ESP + 0x13],0x0 */
    {   /* 004d5105 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5106 CALL 0x4c1720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d510bu);
        recomp_call(c, 0x4c1720u);
    }
    c->eip = 0x4d5106u; recomp_jump(c, 0x4d510bu); return;
}
__attribute__((noinline)) void fn_004d510b(X86 *RECOMP_CTX c) {
    {   /* 004d510b ADD ESP,0x4 */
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
    {   /* 004d510e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5110u; recomp_jump(c, 0x4d5206u); return; }  /* 004d5110 JE 0x4d5206 */
    c->eip = 0x4d5110u; recomp_jump(c, 0x4d5116u); return;
}
__attribute__((noinline)) void fn_004d5116(X86 *RECOMP_CTX c) {
    {   /* 004d5116 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5118 PUSH 0xab4624 */
        uint32_t v_ = 0xab4624u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d511d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5122 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5124 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5125 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4d512au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4d5125u; recomp_jump(c, 0x4d512au); return;
}
__attribute__((noinline)) void fn_004d512a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004d512a MOV EDX,dword ptr [EAX] */
    {   /* 004d512c ADD ESP,0x14 */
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
    c->r[1] = c->r[0];  /* 004d512f MOV ECX,EAX */
    {   /* 004d5131 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4d5133u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d5131u; recomp_jump(c, 0x4d5133u); return;
}
__attribute__((noinline)) void fn_004d5133(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0x18u);  /* 004d5133 LEA ESI,dword ptr [EBP + 0x18] */
    c->r[3] = c->r[0];  /* 004d5136 MOV EBX,EAX */
    c->r[0] = rd32(c->r[6]);  /* 004d5138 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004d513a MOV ECX,ESI */
    {   /* 004d513c CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x4d513eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d513cu; recomp_jump(c, 0x4d513eu); return;
}
__attribute__((noinline)) void fn_004d513e(X86 *RECOMP_CTX c) {
    {   /* 004d513e CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d5140u; recomp_jump(c, 0x4d51fdu); return; }  /* 004d5140 JNE 0x4d51fd */
    c->eip = 0x4d5140u; recomp_jump(c, 0x4d5146u); return;
}
__attribute__((noinline)) void fn_004d5146(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[7] + 0x4u)));  /* 004d5146 MOVZX EAX,byte ptr [EDI + 0x4] */
    {   /* 004d514a ADD EAX,-0x31 */
        uint32_t a_ = c->r[0], b_ = 0xffffffcfu;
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
    {   /* 004d514d CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4d5150u; recomp_jump(c, 0x4d521au); return; }  /* 004d5150 JA 0x4d521a */
    c->eip = 0x4d5150u; recomp_jump(c, 0x4d5156u); return;
}
__attribute__((noinline)) void fn_004d5156(X86 *RECOMP_CTX c) {
    {   /* 004d5156 JMP dword ptr [EAX*0x4 + 0x4d5228] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x4d5228u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004d515d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004d515d MOV ECX,EBP */
    {   /* 004d515f CALL 0x4d0fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5164u);
        recomp_call(c, 0x4d0fd0u);
    }
    c->eip = 0x4d515fu; recomp_jump(c, 0x4d5164u); return;
}
__attribute__((noinline)) void fn_004d5164(X86 *RECOMP_CTX c) {
    {   /* 004d5164 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d5165 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d5167 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[4] + 0xbu), (uint8_t)((!c->eflags_zf) ? 1u : 0u));  /* 004d5168 SETNE byte ptr [ESP + 0xb] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xbu))) & 0xffu);  /* 004d516d MOV AL,byte ptr [ESP + 0xb] */
    {   /* 004d5171 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004d5172 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004d5173 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d5174 RET 0x4 */
}
__attribute__((noinline)) void fn_004d5177(X86 *RECOMP_CTX c) {
    {   /* 004d5177 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5179 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d517e PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5183 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5185 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5186 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4d518bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4d5186u; recomp_jump(c, 0x4d518bu); return;
}
__attribute__((noinline)) void fn_004d518b(X86 *RECOMP_CTX c) {
    {   /* 004d518b ADD ESP,0x14 */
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
    c->r[1] = c->r[5];  /* 004d518e MOV ECX,EBP */
    c->r[6] = c->r[0];  /* 004d5190 MOV ESI,EAX */
    {   /* 004d5192 CALL 0x4d0fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5197u);
        recomp_call(c, 0x4d0fd0u);
    }
    c->eip = 0x4d5192u; recomp_jump(c, 0x4d5197u); return;
}
__attribute__((noinline)) void fn_004d5197(X86 *RECOMP_CTX c) {
    {   /* 004d5197 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5199u; recomp_jump(c, 0x4d51bbu); return; }  /* 004d5199 JE 0x4d51bb */
    c->eip = 0x4d5199u; recomp_jump(c, 0x4d519bu); return;
}
__attribute__((noinline)) void fn_004d519b(X86 *RECOMP_CTX c) {
    {   /* 004d519b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d519du; recomp_jump(c, 0x4d521au); return; }  /* 004d519d JE 0x4d521a */
    c->eip = 0x4d519du; recomp_jump(c, 0x4d519fu); return;
}
__attribute__((noinline)) void fn_004d519f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004d519f MOV ECX,ESI */
    {   /* 004d51a1 CALL 0x4d0fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d51a6u);
        recomp_call(c, 0x4d0fd0u);
    }
    c->eip = 0x4d51a1u; recomp_jump(c, 0x4d51a6u); return;
}
__attribute__((noinline)) void fn_004d51a6(X86 *RECOMP_CTX c) {
    {   /* 004d51a6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d51a8u; recomp_jump(c, 0x4d521au); return; }  /* 004d51a8 JNE 0x4d521a */
    c->eip = 0x4d51a8u; recomp_jump(c, 0x4d51aau); return;
}
__attribute__((noinline)) void fn_004d51aa(X86 *RECOMP_CTX c) {
    {   /* 004d51aa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d51ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[4] + 0xbu), (uint8_t)(0x1u));  /* 004d51ac MOV byte ptr [ESP + 0xb],0x1 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xbu))) & 0xffu);  /* 004d51b1 MOV AL,byte ptr [ESP + 0xb] */
    {   /* 004d51b5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004d51b6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004d51b7 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d51b8 RET 0x4 */
}
__attribute__((noinline)) void fn_004d51bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 004d51bb MOV EAX,dword ptr [EBP + 0x8] */
    c->r[7] = 0x8000u;  /* 004d51be MOV EDI,0x8000 */
    {   /* 004d51c3 TEST EDI,EAX */
        uint32_t r_ = (c->r[7] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d51c5u; recomp_jump(c, 0x4d51ecu); return; }  /* 004d51c5 JE 0x4d51ec */
    c->eip = 0x4d51c5u; recomp_jump(c, 0x4d51c7u); return;
}
__attribute__((noinline)) void fn_004d51c7(X86 *RECOMP_CTX c) {
    {   /* 004d51c7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d51c9u; recomp_jump(c, 0x4d521au); return; }  /* 004d51c9 JE 0x4d521a */
    c->eip = 0x4d51c9u; recomp_jump(c, 0x4d51cbu); return;
}
__attribute__((noinline)) void fn_004d51cb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004d51cb MOV ECX,ESI */
    {   /* 004d51cd CALL 0x4d0fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d51d2u);
        recomp_call(c, 0x4d0fd0u);
    }
    c->eip = 0x4d51cdu; recomp_jump(c, 0x4d51d2u); return;
}
__attribute__((noinline)) void fn_004d51d2(X86 *RECOMP_CTX c) {
    {   /* 004d51d2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d51d4u; recomp_jump(c, 0x4d51ecu); return; }  /* 004d51d4 JNE 0x4d51ec */
    c->eip = 0x4d51d4u; recomp_jump(c, 0x4d51d6u); return;
}
__attribute__((noinline)) void fn_004d51d6(X86 *RECOMP_CTX c) {
    {   /* 004d51d6 TEST dword ptr [ESI + 0x8],EDI */
        uint32_t r_ = (rd32((c->r[6] + 0x8u)) & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d51d9u; recomp_jump(c, 0x4d521au); return; }  /* 004d51d9 JNE 0x4d521a */
    c->eip = 0x4d51d9u; recomp_jump(c, 0x4d51dbu); return;
}
__attribute__((noinline)) void fn_004d51db(X86 *RECOMP_CTX c) {
    {   /* 004d51db POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d51dc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[4] + 0xbu), (uint8_t)(0x1u));  /* 004d51dd MOV byte ptr [ESP + 0xb],0x1 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xbu))) & 0xffu);  /* 004d51e2 MOV AL,byte ptr [ESP + 0xb] */
    {   /* 004d51e6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004d51e7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004d51e8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d51e9 RET 0x4 */
}
__attribute__((noinline)) void fn_004d51ec(X86 *RECOMP_CTX c) {
    {   /* 004d51ec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d51ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[4] + 0xbu), (uint8_t)(0x0u));  /* 004d51ee MOV byte ptr [ESP + 0xb],0x0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xbu))) & 0xffu);  /* 004d51f3 MOV AL,byte ptr [ESP + 0xb] */
    {   /* 004d51f7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004d51f8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004d51f9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d51fa RET 0x4 */
}
__attribute__((noinline)) void fn_004d51fd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004d51fd MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004d51ff MOV ECX,ESI */
    {   /* 004d5201 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4d5203u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d5201u; recomp_jump(c, 0x4d5203u); return;
}
__attribute__((noinline)) void fn_004d5203(X86 *RECOMP_CTX c) {
    {   /* 004d5203 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4d5204u; recomp_jump(c, 0x4d520fu); return;  /* 004d5204 JMP 0x4d520f */
}
__attribute__((noinline)) void fn_004d5206(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 004d5206 MOV EAX,dword ptr [EBP + 0x18] */
    c->r[1] = (c->r[5] + 0x18u);  /* 004d5209 LEA ECX,dword ptr [EBP + 0x18] */
    {   /* 004d520c CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x4d520eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d520cu; recomp_jump(c, 0x4d520eu); return;
}
__attribute__((noinline)) void fn_004d520e(X86 *RECOMP_CTX c) {
    {   /* 004d520e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4d520eu; recomp_jump(c, 0x4d520fu); return;
}
__attribute__((noinline)) void fn_004d520f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004d520f MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 004d5211 MOV ECX,EAX */
    {   /* 004d5213 CALL dword ptr [EDX + 0x34] */
        uint32_t t_ = rd32((c->r[2] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d5216u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d5213u; recomp_jump(c, 0x4d5216u); return;
}
__attribute__((noinline)) void fn_004d5216(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 004d5216 MOV byte ptr [ESP + 0x13],AL */
    c->eip = 0x4d5216u; recomp_jump(c, 0x4d521au); return;
}
__attribute__((noinline)) void fn_004d521a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 004d521a MOV AL,byte ptr [ESP + 0x13] */
    {   /* 004d521e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d521f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004d5220 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004d5221 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004d5222 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d5223 RET 0x4 */
}
__attribute__((noinline)) void fn_004d5240(X86 *RECOMP_CTX c) {
    {   /* 004d5240 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5241 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5242 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004d5243 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 004d5247 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d5249 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d524b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004d524c MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x4d524eu; recomp_jump(c, 0x4d5300u); return; }  /* 004d524e JE 0x4d5300 */
    c->eip = 0x4d524eu; recomp_jump(c, 0x4d5254u); return;
}
__attribute__((noinline)) void fn_004d5254(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004d5254 MOV EAX,dword ptr [ESI] */
    {   /* 004d5256 CMP EAX,dword ptr [0xab2408] */
        uint32_t a_ = c->r[0], b_ = rd32(0xab2408u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d525cu; recomp_jump(c, 0x4d5300u); return; }  /* 004d525c JNE 0x4d5300 */
    c->eip = 0x4d525cu; recomp_jump(c, 0x4d5262u); return;
}
__attribute__((noinline)) void fn_004d5262(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004d5262 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004d5265 CMP EAX,0x8 */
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
    if (c->eflags_cf) { c->eip = 0x4d5268u; recomp_jump(c, 0x4d52eeu); return; }  /* 004d5268 JB 0x4d52ee */
    c->eip = 0x4d5268u; recomp_jump(c, 0x4d526eu); return;
}
__attribute__((noinline)) void fn_004d526e(X86 *RECOMP_CTX c) {
    {   /* 004d526e CMP EAX,0xa */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4d5271u; recomp_jump(c, 0x4d52eeu); return; }  /* 004d5271 JA 0x4d52ee */
    c->eip = 0x4d5271u; recomp_jump(c, 0x4d5273u); return;
}
__attribute__((noinline)) void fn_004d5273(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 004d5273 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 004d5276 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5278 PUSH 0xaaf724 */
        uint32_t v_ = 0xaaf724u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d527d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5282 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5284 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5285 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d528au);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4d5285u; recomp_jump(c, 0x4d528au); return;
}
__attribute__((noinline)) void fn_004d528a(X86 *RECOMP_CTX c) {
    {   /* 004d528a ADD ESP,0x4 */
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
    {   /* 004d528d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d528e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5293u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4d528eu; recomp_jump(c, 0x4d5293u); return;
}
__attribute__((noinline)) void fn_004d5293(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004d5293 MOV EBP,EAX */
    {   /* 004d5295 ADD ESP,0x14 */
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
    {   /* 004d5298 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d529au; recomp_jump(c, 0x4d5300u); return; }  /* 004d529a JE 0x4d5300 */
    c->eip = 0x4d529au; recomp_jump(c, 0x4d529cu); return;
}
__attribute__((noinline)) void fn_004d529c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x18u));  /* 004d529c MOV EDX,dword ptr [EDI + 0x18] */
    c->r[1] = (c->r[7] + 0x18u);  /* 004d529f LEA ECX,dword ptr [EDI + 0x18] */
    {   /* 004d52a2 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4d52a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d52a2u; recomp_jump(c, 0x4d52a4u); return;
}
__attribute__((noinline)) void fn_004d52a4(X86 *RECOMP_CTX c) {
    {   /* 004d52a4 CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d52a6u; recomp_jump(c, 0x4d5300u); return; }  /* 004d52a6 JNE 0x4d5300 */
    c->eip = 0x4d52a6u; recomp_jump(c, 0x4d52a8u); return;
}
__attribute__((noinline)) void fn_004d52a8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004d52a8 MOV ECX,EDI */
    {   /* 004d52aa CALL 0x4d0fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d52afu);
        recomp_call(c, 0x4d0fd0u);
    }
    c->eip = 0x4d52aau; recomp_jump(c, 0x4d52afu); return;
}
__attribute__((noinline)) void fn_004d52af(X86 *RECOMP_CTX c) {
    {   /* 004d52af TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d52b1u; recomp_jump(c, 0x4d52cbu); return; }  /* 004d52b1 JE 0x4d52cb */
    c->eip = 0x4d52b1u; recomp_jump(c, 0x4d52b3u); return;
}
__attribute__((noinline)) void fn_004d52b3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 004d52b3 MOV ESI,dword ptr [ESI + 0xc] */
    {   /* 004d52b6 CMP ESI,0x9 */
        uint32_t a_ = c->r[6], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x4d52b9u; recomp_jump(c, 0x4d5300u); return; }  /* 004d52b9 JB 0x4d5300 */
    c->eip = 0x4d52b9u; recomp_jump(c, 0x4d52bbu); return;
}
__attribute__((noinline)) void fn_004d52bb(X86 *RECOMP_CTX c) {
    {   /* 004d52bb CMP ESI,0xa */
        uint32_t a_ = c->r[6], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4d52beu; recomp_jump(c, 0x4d5300u); return; }  /* 004d52be JA 0x4d5300 */
    c->eip = 0x4d52beu; recomp_jump(c, 0x4d52c0u); return;
}
__attribute__((noinline)) void fn_004d52c0(X86 *RECOMP_CTX c) {
    {   /* 004d52c0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d52c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004d52c2 MOV BL,0x1 */
    {   /* 004d52c4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004d52c5 MOV AL,BL */
    {   /* 004d52c7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d52c8 RET 0x4 */
}
__attribute__((noinline)) void fn_004d52cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 004d52cb MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 004d52ce TEST AH,AH */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & (uint8_t)(c->r[0] >> 8)) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x4d52d0u; recomp_jump(c, 0x4d52e3u); return; }  /* 004d52d0 JNS 0x4d52e3 */
    c->eip = 0x4d52d0u; recomp_jump(c, 0x4d52d2u); return;
}
__attribute__((noinline)) void fn_004d52d2(X86 *RECOMP_CTX c) {
    {   /* 004d52d2 CMP dword ptr [ESI + 0xc],0x9 */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d52d6u; recomp_jump(c, 0x4d5300u); return; }  /* 004d52d6 JNE 0x4d5300 */
    c->eip = 0x4d52d6u; recomp_jump(c, 0x4d52d8u); return;
}
__attribute__((noinline)) void fn_004d52d8(X86 *RECOMP_CTX c) {
    {   /* 004d52d8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d52d9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004d52da MOV BL,0x1 */
    {   /* 004d52dc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004d52dd MOV AL,BL */
    {   /* 004d52df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d52e0 RET 0x4 */
}
__attribute__((noinline)) void fn_004d52e3(X86 *RECOMP_CTX c) {
    {   /* 004d52e3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d52e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004d52e5 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d52e7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004d52e8 MOV AL,BL */
    {   /* 004d52ea POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d52eb RET 0x4 */
}
__attribute__((noinline)) void fn_004d52ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x18u));  /* 004d52ee MOV EAX,dword ptr [EDI + 0x18] */
    c->r[1] = (c->r[7] + 0x18u);  /* 004d52f1 LEA ECX,dword ptr [EDI + 0x18] */
    {   /* 004d52f4 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x4d52f6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d52f4u; recomp_jump(c, 0x4d52f6u); return;
}
__attribute__((noinline)) void fn_004d52f6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004d52f6 MOV EDX,dword ptr [EAX] */
    {   /* 004d52f8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004d52f9 MOV ECX,EAX */
    {   /* 004d52fb CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d52feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d52fbu; recomp_jump(c, 0x4d52feu); return;
}
__attribute__((noinline)) void fn_004d52fe(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004d52fe MOV BL,AL */
    c->eip = 0x4d52feu; recomp_jump(c, 0x4d5300u); return;
}
__attribute__((noinline)) void fn_004d5300(X86 *RECOMP_CTX c) {
    {   /* 004d5300 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d5301 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004d5302 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004d5303 MOV AL,BL */
    {   /* 004d5305 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d5306 RET 0x4 */
}
__attribute__((noinline)) void fn_004d5310(X86 *RECOMP_CTX c) {
    {   /* 004d5310 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5311 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 004d5312 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 004d5316 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d5318 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d531a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004d531b MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x4d531du; recomp_jump(c, 0x4d53c0u); return; }  /* 004d531d JE 0x4d53c0 */
    c->eip = 0x4d531du; recomp_jump(c, 0x4d5323u); return;
}
__attribute__((noinline)) void fn_004d5323(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004d5323 MOV EAX,dword ptr [ESI] */
    {   /* 004d5325 CMP EAX,dword ptr [0xab2408] */
        uint32_t a_ = c->r[0], b_ = rd32(0xab2408u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d532bu; recomp_jump(c, 0x4d53c0u); return; }  /* 004d532b JNE 0x4d53c0 */
    c->eip = 0x4d532bu; recomp_jump(c, 0x4d5331u); return;
}
__attribute__((noinline)) void fn_004d5331(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x18u));  /* 004d5331 MOV EDX,dword ptr [EDI + 0x18] */
    c->r[1] = (c->r[7] + 0x18u);  /* 004d5334 LEA ECX,dword ptr [EDI + 0x18] */
    {   /* 004d5337 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4d5339u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d5337u; recomp_jump(c, 0x4d5339u); return;
}
__attribute__((noinline)) void fn_004d5339(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 004d5339 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 004d533c CMP EDX,0x6 */
        uint32_t a_ = c->r[2], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 004d533f MOV ECX,EAX */
    if (c->eflags_zf) { c->eip = 0x4d5341u; recomp_jump(c, 0x4d536cu); return; }  /* 004d5341 JE 0x4d536c */
    c->eip = 0x4d5341u; recomp_jump(c, 0x4d5343u); return;
}
__attribute__((noinline)) void fn_004d5343(X86 *RECOMP_CTX c) {
    {   /* 004d5343 CMP EDX,0x7 */
        uint32_t a_ = c->r[2], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4d5346u; recomp_jump(c, 0x4d534du); return; }  /* 004d5346 JBE 0x4d534d */
    c->eip = 0x4d5346u; recomp_jump(c, 0x4d5348u); return;
}
__attribute__((noinline)) void fn_004d5348(X86 *RECOMP_CTX c) {
    {   /* 004d5348 CMP EDX,0xa */
        uint32_t a_ = c->r[2], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4d534bu; recomp_jump(c, 0x4d537eu); return; }  /* 004d534b JBE 0x4d537e */
    c->eip = 0x4d534bu; recomp_jump(c, 0x4d534du); return;
}
__attribute__((noinline)) void fn_004d534d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004d534d MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004d5351 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5353u; recomp_jump(c, 0x4d53c0u); return; }  /* 004d5353 JE 0x4d53c0 */
    c->eip = 0x4d5353u; recomp_jump(c, 0x4d5355u); return;
}
__attribute__((noinline)) void fn_004d5355(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004d5355 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[1]);  /* 004d5359 MOV EDX,dword ptr [ECX] */
    {   /* 004d535b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d535c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d535d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d535e CALL dword ptr [EDX + 0xbc] */
        uint32_t t_ = rd32((c->r[2] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x4d5364u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d535eu; recomp_jump(c, 0x4d5364u); return;
}
__attribute__((noinline)) void fn_004d5364(X86 *RECOMP_CTX c) {
    {   /* 004d5364 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d5365 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004d5366 MOV BL,AL */
    {   /* 004d5368 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 004d5369 RET 0xc */
}
__attribute__((noinline)) void fn_004d536c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 004d536c MOV AL,byte ptr [ESP + 0x14] */
    {   /* 004d5370 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d5372u; recomp_jump(c, 0x4d537eu); return; }  /* 004d5372 JNE 0x4d537e */
    c->eip = 0x4d5372u; recomp_jump(c, 0x4d5374u); return;
}
__attribute__((noinline)) void fn_004d5374(X86 *RECOMP_CTX c) {
    {   /* 004d5374 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d5375 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d5377 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004d5378 MOV AL,BL */
    {   /* 004d537a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 004d537b RET 0xc */
}
__attribute__((noinline)) void fn_004d537e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004d537e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 004d5381 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5382 CALL 0x465210 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5387u);
        recomp_call(c, 0x465210u);
    }
    c->eip = 0x4d5382u; recomp_jump(c, 0x4d5387u); return;
}
__attribute__((noinline)) void fn_004d5387(X86 *RECOMP_CTX c) {
    {   /* 004d5387 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5389u; recomp_jump(c, 0x4d53c0u); return; }  /* 004d5389 JE 0x4d53c0 */
    c->eip = 0x4d5389u; recomp_jump(c, 0x4d538bu); return;
}
__attribute__((noinline)) void fn_004d538b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 004d538b MOV AL,byte ptr [ESP + 0x18] */
    {   /* 004d538f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5391u; recomp_jump(c, 0x4d53beu); return; }  /* 004d5391 JE 0x4d53be */
    c->eip = 0x4d5391u; recomp_jump(c, 0x4d5393u); return;
}
__attribute__((noinline)) void fn_004d5393(X86 *RECOMP_CTX c) {
    {   /* 004d5393 CMP dword ptr [ESI + 0xc],0x6 */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5397u; recomp_jump(c, 0x4d53beu); return; }  /* 004d5397 JE 0x4d53be */
    c->eip = 0x4d5397u; recomp_jump(c, 0x4d5399u); return;
}
__attribute__((noinline)) void fn_004d5399(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004d5399 MOV ECX,EDI */
    {   /* 004d539b CALL 0x4d0fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d53a0u);
        recomp_call(c, 0x4d0fd0u);
    }
    c->eip = 0x4d539bu; recomp_jump(c, 0x4d53a0u); return;
}
__attribute__((noinline)) void fn_004d53a0(X86 *RECOMP_CTX c) {
    {   /* 004d53a0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d53a2u; recomp_jump(c, 0x4d53aau); return; }  /* 004d53a2 JE 0x4d53aa */
    c->eip = 0x4d53a2u; recomp_jump(c, 0x4d53a4u); return;
}
__attribute__((noinline)) void fn_004d53a4(X86 *RECOMP_CTX c) {
    {   /* 004d53a4 CMP dword ptr [ESI + 0xc],0x8 */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4d53a8u; recomp_jump(c, 0x4d53bcu); return;  /* 004d53a8 JMP 0x4d53bc */
}
__attribute__((noinline)) void fn_004d53aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 004d53aa MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 004d53ad TEST AH,AH */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & (uint8_t)(c->r[0] >> 8)) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004d53af MOV EAX,dword ptr [ESI + 0xc] */
    if (!c->eflags_sf) { c->eip = 0x4d53b2u; recomp_jump(c, 0x4d53b9u); return; }  /* 004d53b2 JNS 0x4d53b9 */
    c->eip = 0x4d53b2u; recomp_jump(c, 0x4d53b4u); return;
}
__attribute__((noinline)) void fn_004d53b4(X86 *RECOMP_CTX c) {
    {   /* 004d53b4 CMP EAX,0xa */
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
    c->eip = 0x4d53b7u; recomp_jump(c, 0x4d53bcu); return;  /* 004d53b7 JMP 0x4d53bc */
}
__attribute__((noinline)) void fn_004d53b9(X86 *RECOMP_CTX c) {
    {   /* 004d53b9 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4d53b9u; recomp_jump(c, 0x4d53bcu); return;
}
__attribute__((noinline)) void fn_004d53bc(X86 *RECOMP_CTX c) {
    if (!c->eflags_zf) { c->eip = 0x4d53bcu; recomp_jump(c, 0x4d53c0u); return; }  /* 004d53bc JNE 0x4d53c0 */
    c->eip = 0x4d53bcu; recomp_jump(c, 0x4d53beu); return;
}
__attribute__((noinline)) void fn_004d53be(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004d53be MOV BL,0x1 */
    c->eip = 0x4d53beu; recomp_jump(c, 0x4d53c0u); return;
}
__attribute__((noinline)) void fn_004d53c0(X86 *RECOMP_CTX c) {
    {   /* 004d53c0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d53c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004d53c2 MOV AL,BL */
    {   /* 004d53c4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 004d53c5 RET 0xc */
}
__attribute__((noinline)) void fn_004d53d0(X86 *RECOMP_CTX c) {
    {   /* 004d53d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d53d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 004d53d2 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 004d53d6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 004d53d8 MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x4d53dau; recomp_jump(c, 0x4d5499u); return; }  /* 004d53da JE 0x4d5499 */
    c->eip = 0x4d53dau; recomp_jump(c, 0x4d53e0u); return;
}
__attribute__((noinline)) void fn_004d53e0(X86 *RECOMP_CTX c) {
    {   /* 004d53e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 004d53e1 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 004d53e5 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0x0u));  /* 004d53e7 MOV dword ptr [ESI],0x0 */
    if (c->eflags_zf) { c->eip = 0x4d53edu; recomp_jump(c, 0x4d5498u); return; }  /* 004d53ed JE 0x4d5498 */
    c->eip = 0x4d53edu; recomp_jump(c, 0x4d53f3u); return;
}
__attribute__((noinline)) void fn_004d53f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x18u));  /* 004d53f3 MOV EAX,dword ptr [EBX + 0x18] */
    c->r[1] = (c->r[3] + 0x18u);  /* 004d53f6 LEA ECX,dword ptr [EBX + 0x18] */
    {   /* 004d53f9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d53fa CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x4d53fcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d53fau; recomp_jump(c, 0x4d53fcu); return;
}
__attribute__((noinline)) void fn_004d53fc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004d53fc MOV EDI,EAX */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 004d53fe MOV EAX,dword ptr [EBP + 0xc] */
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 004d5401 MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 004d5404 DEC EAX */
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
    {   /* 004d5405 CMP EAX,0x5 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 004d5408 MOV dword ptr [ESP + 0x18],ECX */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 004d540c MOV byte ptr [ESP + 0x14],0x0 */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4d5411u; recomp_jump(c, 0x4d5497u); return; }  /* 004d5411 JA 0x4d5497 */
    c->eip = 0x4d5411u; recomp_jump(c, 0x4d5417u); return;
}
__attribute__((noinline)) void fn_004d5417(X86 *RECOMP_CTX c) {
    {   /* 004d5417 JMP dword ptr [EAX*0x4 + 0x4d54a0] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x4d54a0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004d541e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004d541e MOV ECX,EDI */
    {   /* 004d5420 CALL 0x4c1650 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5425u);
        recomp_call(c, 0x4c1650u);
    }
    c->eip = 0x4d5420u; recomp_jump(c, 0x4d5425u); return;
}
__attribute__((noinline)) void fn_004d5425(X86 *RECOMP_CTX c) {
    {   /* 004d5425 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5427u; recomp_jump(c, 0x4d542eu); return; }  /* 004d5427 JE 0x4d542e */
    c->eip = 0x4d5427u; recomp_jump(c, 0x4d5429u); return;
}
__attribute__((noinline)) void fn_004d5429(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x14u), (uint8_t)(0x1u));  /* 004d5429 MOV byte ptr [ESP + 0x14],0x1 */
    c->eip = 0x4d5429u; recomp_jump(c, 0x4d542eu); return;
}
__attribute__((noinline)) void fn_004d542e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004d542e MOV ECX,EDI */
    {   /* 004d5430 CALL 0x4c2380 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5435u);
        recomp_call(c, 0x4c2380u);
    }
    c->eip = 0x4d5430u; recomp_jump(c, 0x4d5435u); return;
}
__attribute__((noinline)) void fn_004d5435(X86 *RECOMP_CTX c) {
    {   /* 004d5435 CMP dword ptr [EBP + 0x8],EAX */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x4d5438u; recomp_jump(c, 0x4d5442u); return; }  /* 004d5438 JE 0x4d5442 */
    c->eip = 0x4d5438u; recomp_jump(c, 0x4d543au); return;
}
__attribute__((noinline)) void fn_004d543a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 004d543a MOV AL,byte ptr [ESP + 0x14] */
    {   /* 004d543e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5440u; recomp_jump(c, 0x4d5497u); return; }  /* 004d5440 JE 0x4d5497 */
    c->eip = 0x4d5440u; recomp_jump(c, 0x4d5442u); return;
}
__attribute__((noinline)) void fn_004d5442(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xab2408u);  /* 004d5442 MOV ECX,dword ptr [0xab2408] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 004d5448 MOV dword ptr [ESI],ECX */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x6u));  /* 004d544a MOV dword ptr [ESI + 0xc],0x6 */
    c->eip = 0x4d5451u; recomp_jump(c, 0x4d5488u); return;  /* 004d5451 JMP 0x4d5488 */
}
__attribute__((noinline)) void fn_004d5453(X86 *RECOMP_CTX c) {
    {   /* 004d5453 CMP dword ptr [EBP + 0x8],ECX */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x4d5456u; recomp_jump(c, 0x4d5497u); return; }  /* 004d5456 JNE 0x4d5497 */
    c->eip = 0x4d5456u; recomp_jump(c, 0x4d5458u); return;
}
__attribute__((noinline)) void fn_004d5458(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xab2408u);  /* 004d5458 MOV EAX,dword ptr [0xab2408] */
    c->r[1] = c->r[3];  /* 004d545d MOV ECX,EBX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 004d545f MOV dword ptr [ESI],EAX */
    {   /* 004d5461 CALL 0x4d0fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5466u);
        recomp_call(c, 0x4d0fd0u);
    }
    c->eip = 0x4d5461u; recomp_jump(c, 0x4d5466u); return;
}
__attribute__((noinline)) void fn_004d5466(X86 *RECOMP_CTX c) {
    {   /* 004d5466 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5468u; recomp_jump(c, 0x4d5473u); return; }  /* 004d5468 JE 0x4d5473 */
    c->eip = 0x4d5468u; recomp_jump(c, 0x4d546au); return;
}
__attribute__((noinline)) void fn_004d546a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(0x8u));  /* 004d546a MOV dword ptr [ESI + 0xc],0x8 */
    c->eip = 0x4d5471u; recomp_jump(c, 0x4d5488u); return;  /* 004d5471 JMP 0x4d5488 */
}
__attribute__((noinline)) void fn_004d5473(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 004d5473 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 004d5476 AND ECX,0x8000 */
        uint32_t r_ = (c->r[1] & 0x8000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d547c NEG ECX */
        uint32_t b_ = c->r[1], a_ = 0u;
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
    {   /* 004d547e SBB ECX,ECX */
        uint32_t a_ = c->r[1], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d5480 NEG ECX */
        uint32_t b_ = c->r[1], a_ = 0u;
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
    {   /* 004d5482 ADD ECX,0x9 */
        uint32_t a_ = c->r[1], b_ = 0x9u;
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
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 004d5485 MOV dword ptr [ESI + 0xc],ECX */
    c->eip = 0x4d5485u; recomp_jump(c, 0x4d5488u); return;
}
__attribute__((noinline)) void fn_004d5488(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 004d5488 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 004d548c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 004d548e MOV dword ptr [ESI + 0x8],EDX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 004d5491 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 004d5494 MOV dword ptr [ESI + 0x10],EAX */
    c->eip = 0x4d5494u; recomp_jump(c, 0x4d5497u); return;
}
__attribute__((noinline)) void fn_004d5497(X86 *RECOMP_CTX c) {
    {   /* 004d5497 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4d5497u; recomp_jump(c, 0x4d5498u); return;
}
__attribute__((noinline)) void fn_004d5498(X86 *RECOMP_CTX c) {
    {   /* 004d5498 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x4d5498u; recomp_jump(c, 0x4d5499u); return;
}
__attribute__((noinline)) void fn_004d5499(X86 *RECOMP_CTX c) {
    {   /* 004d5499 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004d549a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004d549b RET 0x8 */
}
__attribute__((noinline)) void fn_004d54c0(X86 *RECOMP_CTX c) {
    {   /* 004d54c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004d54c1 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x44u);  /* 004d54c3 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 004d54c6 CALL 0x41f890 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d54cbu);
        recomp_call(c, 0x41f890u);
    }
    c->eip = 0x4d54c6u; recomp_jump(c, 0x4d54cbu); return;
}
__attribute__((noinline)) void fn_004d54cb(X86 *RECOMP_CTX c) {
    {   /* 004d54cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d54cdu; recomp_jump(c, 0x4d54d4u); return; }  /* 004d54cd JE 0x4d54d4 */
    c->eip = 0x4d54cdu; recomp_jump(c, 0x4d54cfu); return;
}
__attribute__((noinline)) void fn_004d54cf(X86 *RECOMP_CTX c) {
    {   /* 004d54cf XOR AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] ^ (uint16_t)c->r[0]) & 0xffffu;
        c->r[0] = (c->r[0] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d54d2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004d54d3 RET */
}
__attribute__((noinline)) void fn_004d54d4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x3cu));  /* 004d54d4 MOV ESI,dword ptr [ESI + 0x3c] */
    {   /* 004d54d7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d54d9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d54dbu; recomp_jump(c, 0x4d5512u); return; }  /* 004d54db JE 0x4d5512 */
    c->eip = 0x4d54dbu; recomp_jump(c, 0x4d54ddu); return;
}
__attribute__((noinline)) void fn_004d54dd(X86 *RECOMP_CTX c) {
    {   /* 004d54dd CMP word ptr [ESI + 0x20a],AX */
        uint32_t ad_ = (c->r[6] + 0x20au);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4d54e4u; recomp_jump(c, 0x4d5512u); return; }  /* 004d54e4 JBE 0x4d5512 */
    c->eip = 0x4d54e4u; recomp_jump(c, 0x4d54e6u); return;
}
__attribute__((noinline)) void fn_004d54e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x204u));  /* 004d54e6 MOV ECX,dword ptr [ESI + 0x204] */
    c->r[1] = rd32(c->r[1]);  /* 004d54ec MOV ECX,dword ptr [ECX] */
    {   /* 004d54ee TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d54f0u; recomp_jump(c, 0x4d5512u); return; }  /* 004d54f0 JE 0x4d5512 */
    c->eip = 0x4d54f0u; recomp_jump(c, 0x4d54f2u); return;
}
__attribute__((noinline)) void fn_004d54f2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 004d54f2 MOV EDX,dword ptr [ECX + 0xc] */
    {   /* 004d54f5 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d54f7u; recomp_jump(c, 0x4d5512u); return; }  /* 004d54f7 JE 0x4d5512 */
    c->eip = 0x4d54f7u; recomp_jump(c, 0x4d54f9u); return;
}
__attribute__((noinline)) void fn_004d54f9(X86 *RECOMP_CTX c) {
    {   /* 004d54f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004d54fa MOV ECX,ESI */
    {   /* 004d54fc CALL 0x405090 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5501u);
        recomp_call(c, 0x405090u);
    }
    c->eip = 0x4d54fcu; recomp_jump(c, 0x4d5501u); return;
}
__attribute__((noinline)) void fn_004d5501(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004d5501 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 004d5504 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5505 PUSH 0xb48460 */
        uint32_t v_ = 0xb48460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d550a CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d550fu);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x4d550au; recomp_jump(c, 0x4d550fu); return;
}
__attribute__((noinline)) void fn_004d550f(X86 *RECOMP_CTX c) {
    {   /* 004d550f ADD ESP,0x8 */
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
    c->eip = 0x4d550fu; recomp_jump(c, 0x4d5512u); return;
}
__attribute__((noinline)) void fn_004d5512(X86 *RECOMP_CTX c) {
    {   /* 004d5512 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5513 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5514 CALL 0x4d0400 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5519u);
        recomp_call(c, 0x4d0400u);
    }
    c->eip = 0x4d5514u; recomp_jump(c, 0x4d5519u); return;
}
__attribute__((noinline)) void fn_004d5519(X86 *RECOMP_CTX c) {
    {   /* 004d5519 ADD ESP,0x4 */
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
    {   /* 004d551c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 004d551e MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x4d5520u; recomp_jump(c, 0x4d5527u); return; }  /* 004d5520 JE 0x4d5527 */
    c->eip = 0x4d5520u; recomp_jump(c, 0x4d5522u); return;
}
__attribute__((noinline)) void fn_004d5522(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 004d5522 MOV ESI,dword ptr [ESI + 0xc] */
    c->eip = 0x4d5525u; recomp_jump(c, 0x4d5529u); return;  /* 004d5525 JMP 0x4d5529 */
}
__attribute__((noinline)) void fn_004d5527(X86 *RECOMP_CTX c) {
    {   /* 004d5527 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4d5527u; recomp_jump(c, 0x4d5529u); return;
}
__attribute__((noinline)) void fn_004d5529(X86 *RECOMP_CTX c) {
    {   /* 004d5529 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d552a PUSH 0xb48460 */
        uint32_t v_ = 0xb48460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d552f CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5534u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x4d552fu; recomp_jump(c, 0x4d5534u); return;
}
__attribute__((noinline)) void fn_004d5534(X86 *RECOMP_CTX c) {
    {   /* 004d5534 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5535 CALL 0x4d0400 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d553au);
        recomp_call(c, 0x4d0400u);
    }
    c->eip = 0x4d5535u; recomp_jump(c, 0x4d553au); return;
}
__attribute__((noinline)) void fn_004d553a(X86 *RECOMP_CTX c) {
    {   /* 004d553a ADD ESP,0xc */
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
    {   /* 004d553d ADD EAX,EDI */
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
    {   /* 004d553f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d5540 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004d5541 RET */
}
__attribute__((noinline)) void fn_004d5550(X86 *RECOMP_CTX c) {
    {   /* 004d5550 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x3cu));  /* 004d5551 MOV ESI,dword ptr [ECX + 0x3c] */
    {   /* 004d5554 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d5556 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5558u; recomp_jump(c, 0x4d5586u); return; }  /* 004d5558 JE 0x4d5586 */
    c->eip = 0x4d5558u; recomp_jump(c, 0x4d555au); return;
}
__attribute__((noinline)) void fn_004d555a(X86 *RECOMP_CTX c) {
    {   /* 004d555a CMP word ptr [ESI + 0x20a],AX */
        uint32_t ad_ = (c->r[6] + 0x20au);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4d5561u; recomp_jump(c, 0x4d5586u); return; }  /* 004d5561 JBE 0x4d5586 */
    c->eip = 0x4d5561u; recomp_jump(c, 0x4d5563u); return;
}
__attribute__((noinline)) void fn_004d5563(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x204u));  /* 004d5563 MOV ECX,dword ptr [ESI + 0x204] */
    c->r[1] = rd32(c->r[1]);  /* 004d5569 MOV ECX,dword ptr [ECX] */
    {   /* 004d556b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d556du; recomp_jump(c, 0x4d5586u); return; }  /* 004d556d JE 0x4d5586 */
    c->eip = 0x4d556du; recomp_jump(c, 0x4d556fu); return;
}
__attribute__((noinline)) void fn_004d556f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 004d556f MOV EDX,dword ptr [ECX + 0xc] */
    {   /* 004d5572 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5574u; recomp_jump(c, 0x4d5586u); return; }  /* 004d5574 JE 0x4d5586 */
    c->eip = 0x4d5574u; recomp_jump(c, 0x4d5576u); return;
}
__attribute__((noinline)) void fn_004d5576(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 004d5576 MOV ECX,EDX */
    {   /* 004d5578 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5579 PUSH 0xb48460 */
        uint32_t v_ = 0xb48460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d557e CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5583u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x4d557eu; recomp_jump(c, 0x4d5583u); return;
}
__attribute__((noinline)) void fn_004d5583(X86 *RECOMP_CTX c) {
    {   /* 004d5583 ADD ESP,0x8 */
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
    c->eip = 0x4d5583u; recomp_jump(c, 0x4d5586u); return;
}
__attribute__((noinline)) void fn_004d5586(X86 *RECOMP_CTX c) {
    {   /* 004d5586 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d558b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d558c CALL 0x4d0480 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5591u);
        recomp_call(c, 0x4d0480u);
    }
    c->eip = 0x4d558cu; recomp_jump(c, 0x4d5591u); return;
}
__attribute__((noinline)) void fn_004d5591(X86 *RECOMP_CTX c) {
    {   /* 004d5591 ADD ESP,0x8 */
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
    {   /* 004d5594 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5596u; recomp_jump(c, 0x4d559fu); return; }  /* 004d5596 JE 0x4d559f */
    c->eip = 0x4d5596u; recomp_jump(c, 0x4d5598u); return;
}
__attribute__((noinline)) void fn_004d5598(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 004d5598 MOV ESI,dword ptr [ESI + 0xc] */
    {   /* 004d559b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d559du; recomp_jump(c, 0x4d55b1u); return; }  /* 004d559d JNE 0x4d55b1 */
    c->eip = 0x4d559du; recomp_jump(c, 0x4d559fu); return;
}
__attribute__((noinline)) void fn_004d559f(X86 *RECOMP_CTX c) {
    {   /* 004d559f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d55a1 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d55a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d55a7 CALL 0x4d0480 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d55acu);
        recomp_call(c, 0x4d0480u);
    }
    c->eip = 0x4d55a7u; recomp_jump(c, 0x4d55acu); return;
}
__attribute__((noinline)) void fn_004d55ac(X86 *RECOMP_CTX c) {
    {   /* 004d55ac ADD ESP,0x8 */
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
    {   /* 004d55af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004d55b0 RET */
}
__attribute__((noinline)) void fn_004d55b1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004d55b1 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004d55b3 MOV ECX,ESI */
    {   /* 004d55b5 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d55b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d55b5u; recomp_jump(c, 0x4d55b8u); return;
}
__attribute__((noinline)) void fn_004d55b8(X86 *RECOMP_CTX c) {
    {   /* 004d55b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d55bau; recomp_jump(c, 0x4d55ceu); return; }  /* 004d55ba JE 0x4d55ce */
    c->eip = 0x4d55bau; recomp_jump(c, 0x4d55bcu); return;
}
__attribute__((noinline)) void fn_004d55bc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 004d55bc LEA ESP,dword ptr [ESP] */
    c->eip = 0x4d55bcu; recomp_jump(c, 0x4d55c0u); return;
}
__attribute__((noinline)) void fn_004d55c0(X86 *RECOMP_CTX c) {
    {   /* 004d55c0 CMP EAX,0xb48460 */
        uint32_t a_ = c->r[0], b_ = 0xb48460u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d55c5u; recomp_jump(c, 0x4d55e6u); return; }  /* 004d55c5 JE 0x4d55e6 */
    c->eip = 0x4d55c5u; recomp_jump(c, 0x4d55c7u); return;
}
__attribute__((noinline)) void fn_004d55c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004d55c7 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004d55ca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4d55ccu; recomp_jump(c, 0x4d55c0u); return; }  /* 004d55cc JNE 0x4d55c0 */
    c->eip = 0x4d55ccu; recomp_jump(c, 0x4d55ceu); return;
}
__attribute__((noinline)) void fn_004d55ce(X86 *RECOMP_CTX c) {
    {   /* 004d55ce XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4d55ceu; recomp_jump(c, 0x4d55d0u); return;
}
__attribute__((noinline)) void fn_004d55d0(X86 *RECOMP_CTX c) {
    {   /* 004d55d0 NEG AL */
        uint32_t b_ = (uint8_t)c->r[0], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d55d2 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d55d7 SBB EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d55d9 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d55db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d55dc CALL 0x4d0480 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d55e1u);
        recomp_call(c, 0x4d0480u);
    }
    c->eip = 0x4d55dcu; recomp_jump(c, 0x4d55e1u); return;
}
__attribute__((noinline)) void fn_004d55e1(X86 *RECOMP_CTX c) {
    {   /* 004d55e1 ADD ESP,0x8 */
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
    {   /* 004d55e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004d55e5 RET */
}
__attribute__((noinline)) void fn_004d55e6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004d55e6 MOV AL,0x1 */
    c->eip = 0x4d55e8u; recomp_jump(c, 0x4d55d0u); return;  /* 004d55e8 JMP 0x4d55d0 */
}
__attribute__((noinline)) void fn_004d55f0(X86 *RECOMP_CTX c) {
    {   /* 004d55f0 SUB ESP,0x30 */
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
    {   /* 004d55f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d55f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x3cu));  /* 004d55f5 MOV EDI,dword ptr [ECX + 0x3c] */
    {   /* 004d55f8 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d55fa XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d55fc CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4d55feu; recomp_jump(c, 0x4d56b3u); return; }  /* 004d55fe JE 0x4d56b3 */
    c->eip = 0x4d55feu; recomp_jump(c, 0x4d5604u); return;
}
__attribute__((noinline)) void fn_004d5604(X86 *RECOMP_CTX c) {
    {   /* 004d5604 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5605 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x44u));  /* 004d5606 MOV ESI,dword ptr [ESP + 0x44] */
    {   /* 004d560a CMP ESI,EBX */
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
    c->r[5] = 0x3u;  /* 004d560c MOV EBP,0x3 */
    wr8((c->r[4] + 0x10u), (uint8_t)((uint8_t)c->r[3]));  /* 004d5611 MOV byte ptr [ESP + 0x10],BL */
    wr16((c->r[4] + 0x12u), (uint16_t)((uint16_t)c->r[3]));  /* 004d5615 MOV word ptr [ESP + 0x12],BX */
    wr16((c->r[4] + 0x14u), (uint16_t)((uint16_t)c->r[3]));  /* 004d561a MOV word ptr [ESP + 0x14],BX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 004d561f MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 004d5623 MOV dword ptr [ESP + 0x1c],EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 004d5627 MOV dword ptr [ESP + 0x20],EBX */
    if (!c->eflags_zf) { c->eip = 0x4d562bu; recomp_jump(c, 0x4d5631u); return; }  /* 004d562b JNE 0x4d5631 */
    c->eip = 0x4d562bu; recomp_jump(c, 0x4d562du); return;
}
__attribute__((noinline)) void fn_004d562d(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[4] + 0x10u);  /* 004d562d LEA ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x4d562du; recomp_jump(c, 0x4d5631u); return;
}
__attribute__((noinline)) void fn_004d5631(X86 *RECOMP_CTX c) {
    {   /* 004d5631 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 004d5632 MOV dword ptr [ESI + 0x8],ECX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 004d5635 MOV dword ptr [ESI + 0xc],EDI */
    {   /* 004d5638 CALL 0x498b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d563du);
        recomp_call(c, 0x498b10u);
    }
    c->eip = 0x4d5638u; recomp_jump(c, 0x4d563du); return;
}
__attribute__((noinline)) void fn_004d563d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 004d563d MOV dword ptr [ESI + 0x10],EAX */
    {   /* 004d5640 PUSH 0x4d0850 */
        uint32_t v_ = 0x4d0850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2cu);  /* 004d5645 LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 004d5649 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d564a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(0xfu));  /* 004d564b MOV dword ptr [ESP + 0x3c],0xf */
    wr8((c->r[4] + 0x38u), (uint8_t)(0x1u));  /* 004d5653 MOV byte ptr [ESP + 0x38],0x1 */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[6]));  /* 004d5658 MOV dword ptr [ESP + 0x40],ESI */
    {   /* 004d565c CALL 0x6f5680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5661u);
        recomp_call(c, 0x6f5680u);
    }
    c->eip = 0x4d565cu; recomp_jump(c, 0x4d5661u); return;
}
__attribute__((noinline)) void fn_004d5661(X86 *RECOMP_CTX c) {
    {   /* 004d5661 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0x4u))) & 0xffffu);  /* 004d5663 MOV CX,word ptr [ESI + 0x4] */
    {   /* 004d5667 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x2u))) & 0xffffu);  /* 004d5669 MOV AX,word ptr [ESI + 0x2] */
    {   /* 004d566d ADD ESP,0x10 */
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
    {   /* 004d5670 CMP AX,BX */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[0] + c->r[1]);  /* 004d5673 LEA EDX,dword ptr [EAX + ECX*0x1] */
    if (c->eflags_zf) { c->eip = 0x4d5676u; recomp_jump(c, 0x4d569fu); return; }  /* 004d5676 JE 0x4d569f */
    c->eip = 0x4d5676u; recomp_jump(c, 0x4d5678u); return;
}
__attribute__((noinline)) void fn_004d5678(X86 *RECOMP_CTX c) {
    {   /* 004d5678 CMP CX,BX */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d567bu; recomp_jump(c, 0x4d5687u); return; }  /* 004d567b JE 0x4d5687 */
    c->eip = 0x4d567bu; recomp_jump(c, 0x4d567du); return;
}
__attribute__((noinline)) void fn_004d567d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 004d567d MOV CL,byte ptr [ESI] */
    {   /* 004d567f OR CL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[1] | 0x4u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = (c->r[2] + 0x3u);  /* 004d5682 LEA EBP,dword ptr [EDX + 0x3] */
    c->eip = 0x4d5685u; recomp_jump(c, 0x4d5691u); return;  /* 004d5685 JMP 0x4d5691 */
}
__attribute__((noinline)) void fn_004d5687(X86 *RECOMP_CTX c) {
    {   /* 004d5687 CMP AX,BX */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d568au; recomp_jump(c, 0x4d569fu); return; }  /* 004d568a JE 0x4d569f */
    c->eip = 0x4d568au; recomp_jump(c, 0x4d568cu); return;
}
__attribute__((noinline)) void fn_004d568c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 004d568c MOV CL,byte ptr [ESI] */
    {   /* 004d568e OR CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] | 0x1u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4d568eu; recomp_jump(c, 0x4d5691u); return;
}
__attribute__((noinline)) void fn_004d5691(X86 *RECOMP_CTX c) {
    {   /* 004d5691 CMP AX,BX */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[6], (uint8_t)((uint8_t)c->r[1]));  /* 004d5694 MOV byte ptr [ESI],CL */
    if (c->eflags_zf) { c->eip = 0x4d5696u; recomp_jump(c, 0x4d569fu); return; }  /* 004d5696 JE 0x4d569f */
    c->eip = 0x4d5696u; recomp_jump(c, 0x4d5698u); return;
}
__attribute__((noinline)) void fn_004d5698(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 004d5698 LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[5] = (c->r[5] + c->r[1] * 8u);  /* 004d569b LEA EBP,dword ptr [EBP + ECX*0x8] */
    c->eip = 0x4d569bu; recomp_jump(c, 0x4d569fu); return;
}
__attribute__((noinline)) void fn_004d569f(X86 *RECOMP_CTX c) {
    {   /* 004d569f TEST byte ptr [ESI],0x2 */
        uint32_t r_ = (rd8(c->r[6]) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[2];  /* 004d56a2 MOV EAX,EDX */
    if (c->eflags_zf) { c->eip = 0x4d56a4u; recomp_jump(c, 0x4d56a9u); return; }  /* 004d56a4 JE 0x4d56a9 */
    c->eip = 0x4d56a4u; recomp_jump(c, 0x4d56a6u); return;
}
__attribute__((noinline)) void fn_004d56a6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[2] + 0xffffffffu);  /* 004d56a6 LEA EAX,dword ptr [EDX + -0x1] */
    c->eip = 0x4d56a6u; recomp_jump(c, 0x4d56a9u); return;
}
__attribute__((noinline)) void fn_004d56a9(X86 *RECOMP_CTX c) {
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 004d56a9 IMUL EAX,EAX,0x1c */
    {   /* 004d56ac ADD EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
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
    {   /* 004d56ae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[5]) & 0xffffu);  /* 004d56af MOV AX,BP */
    {   /* 004d56b2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x4d56b2u; recomp_jump(c, 0x4d56b3u); return;
}
__attribute__((noinline)) void fn_004d56b3(X86 *RECOMP_CTX c) {
    {   /* 004d56b3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d56b4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004d56b5 ADD ESP,0x30 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d56b8 RET 0x4 */
}
__attribute__((noinline)) void fn_004d56c0(X86 *RECOMP_CTX c) {
    {   /* 004d56c0 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    {   /* 004d56c3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d56c4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004d56c5 MOV EDI,ECX */
    c->r[3] = rd32((c->r[7] + 0x3cu));  /* 004d56c7 MOV EBX,dword ptr [EDI + 0x3c] */
    {   /* 004d56ca TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d56ccu; recomp_jump(c, 0x4d571cu); return; }  /* 004d56cc JE 0x4d571c */
    c->eip = 0x4d56ccu; recomp_jump(c, 0x4d56ceu); return;
}
__attribute__((noinline)) void fn_004d56ce(X86 *RECOMP_CTX c) {
    {   /* 004d56ce PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 004d56cf MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 004d56d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d56d5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d56d6 CALL 0x464c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d56dbu);
        recomp_call(c, 0x464c20u);
    }
    c->eip = 0x4d56d6u; recomp_jump(c, 0x4d56dbu); return;
}
__attribute__((noinline)) void fn_004d56db(X86 *RECOMP_CTX c) {
    {   /* 004d56db XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x4u))) & 0xffffu);  /* 004d56dd MOV AX,word ptr [ESI + 0x4] */
    {   /* 004d56e1 ADD AX,word ptr [ESI + 0x2] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[6] + 0x2u));
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[0] = (c->r[0] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d56e5 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 004d56e7 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 004d56eb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004d56ec MOV ECX,EDI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 004d56ee MOV dword ptr [ESP + 0x34],EAX */
    {   /* 004d56f2 CALL 0x464c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d56f7u);
        recomp_call(c, 0x464c20u);
    }
    c->eip = 0x4d56f2u; recomp_jump(c, 0x4d56f7u); return;
}
__attribute__((noinline)) void fn_004d56f7(X86 *RECOMP_CTX c) {
    {   /* 004d56f7 PUSH 0x4d0930 */
        uint32_t v_ = 0x4d0930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 004d56fc LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 004d5700 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5701 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0xfu));  /* 004d5702 MOV dword ptr [ESP + 0x20],0xf */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 004d570a MOV byte ptr [ESP + 0x1c],0x1 */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 004d570f MOV dword ptr [ESP + 0x24],ESI */
    {   /* 004d5713 CALL 0x6f5680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5718u);
        recomp_call(c, 0x6f5680u);
    }
    c->eip = 0x4d5713u; recomp_jump(c, 0x4d5718u); return;
}
__attribute__((noinline)) void fn_004d5718(X86 *RECOMP_CTX c) {
    {   /* 004d5718 ADD ESP,0xc */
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
    {   /* 004d571b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4d571bu; recomp_jump(c, 0x4d571cu); return;
}
__attribute__((noinline)) void fn_004d571c(X86 *RECOMP_CTX c) {
    {   /* 004d571c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d571d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004d571e ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d5721 RET 0x4 */
}
__attribute__((noinline)) void fn_004d5730(X86 *RECOMP_CTX c) {
    {   /* 004d5730 SUB ESP,0x34 */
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
    c->r[0] = rd32(0xad7800u);  /* 004d5733 MOV EAX,dword ptr [0xad7800] */
    {   /* 004d5738 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5739 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d573b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004d573c MOV ESI,ECX */
    wr8((c->r[4] + 0xau), (uint8_t)((uint8_t)c->r[3]));  /* 004d573e MOV byte ptr [ESP + 0xa],BL */
    {   /* 004d5742 CMP byte ptr [EAX + 0x80],0x16 */
        uint32_t ad_ = (c->r[0] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x16u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004d5749 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x4d574au; recomp_jump(c, 0x4d5765u); return; }  /* 004d574a JAE 0x4d5765 */
    c->eip = 0x4d574au; recomp_jump(c, 0x4d574cu); return;
}
__attribute__((noinline)) void fn_004d574c(X86 *RECOMP_CTX c) {
    {   /* 004d574c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x13u);  /* 004d574e LEA ECX,dword ptr [ESP + 0x13] */
    {   /* 004d5752 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004d5753 MOV ECX,ESI */
    {   /* 004d5755 CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d575au);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x4d5755u; recomp_jump(c, 0x4d575au); return;
}
__attribute__((noinline)) void fn_004d575a(X86 *RECOMP_CTX c) {
    {   /* 004d575a CMP byte ptr [ESP + 0xf],BL */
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
    if (c->eflags_zf) { c->eip = 0x4d575eu; recomp_jump(c, 0x4d5765u); return; }  /* 004d575e JE 0x4d5765 */
    c->eip = 0x4d575eu; recomp_jump(c, 0x4d5760u); return;
}
__attribute__((noinline)) void fn_004d5760(X86 *RECOMP_CTX c) {
    {   /* 004d5760 OR byte ptr [ESP + 0xe],0x1 */
        uint32_t ad_ = (c->r[4] + 0xeu);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4d5760u; recomp_jump(c, 0x4d5765u); return;
}
__attribute__((noinline)) void fn_004d5765(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 004d5765 MOV EDI,dword ptr [ESI + 0x3c] */
    {   /* 004d5768 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4d576au; recomp_jump(c, 0x4d592cu); return; }  /* 004d576a JE 0x4d592c */
    c->eip = 0x4d576au; recomp_jump(c, 0x4d5770u); return;
}
__attribute__((noinline)) void fn_004d5770(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad7800u);  /* 004d5770 MOV EDX,dword ptr [0xad7800] */
    {   /* 004d5776 CMP byte ptr [EDX + 0x80],0x2b */
        uint32_t ad_ = (c->r[2] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x2bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x4d577du; recomp_jump(c, 0x4d578du); return; }  /* 004d577d JB 0x4d578d */
    c->eip = 0x4d577du; recomp_jump(c, 0x4d577fu); return;
}
__attribute__((noinline)) void fn_004d577f(X86 *RECOMP_CTX c) {
    {   /* 004d577f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x12u);  /* 004d5781 LEA EAX,dword ptr [ESP + 0x12] */
    {   /* 004d5785 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004d5786 MOV ECX,ESI */
    {   /* 004d5788 CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d578du);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x4d5788u; recomp_jump(c, 0x4d578du); return;
}
__attribute__((noinline)) void fn_004d578d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004d578d MOV ECX,dword ptr [0xad7800] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x80u))) & 0xffu);  /* 004d5793 MOV AL,byte ptr [ECX + 0x80] */
    {   /* 004d5799 CMP AL,0x16 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x16u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x4d579bu; recomp_jump(c, 0x4d57bau); return; }  /* 004d579b JB 0x4d57ba */
    c->eip = 0x4d579bu; recomp_jump(c, 0x4d579du); return;
}
__attribute__((noinline)) void fn_004d579d(X86 *RECOMP_CTX c) {
    {   /* 004d579d CMP AL,0x2b */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4d579fu; recomp_jump(c, 0x4d57bau); return; }  /* 004d579f JAE 0x4d57ba */
    c->eip = 0x4d579fu; recomp_jump(c, 0x4d57a1u); return;
}
__attribute__((noinline)) void fn_004d57a1(X86 *RECOMP_CTX c) {
    {   /* 004d57a1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x13u);  /* 004d57a3 LEA EDX,dword ptr [ESP + 0x13] */
    {   /* 004d57a7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004d57a8 MOV ECX,ESI */
    {   /* 004d57aa CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d57afu);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x4d57aau; recomp_jump(c, 0x4d57afu); return;
}
__attribute__((noinline)) void fn_004d57af(X86 *RECOMP_CTX c) {
    {   /* 004d57af CMP byte ptr [ESP + 0xf],BL */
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
    if (c->eflags_zf) { c->eip = 0x4d57b3u; recomp_jump(c, 0x4d57bau); return; }  /* 004d57b3 JE 0x4d57ba */
    c->eip = 0x4d57b3u; recomp_jump(c, 0x4d57b5u); return;
}
__attribute__((noinline)) void fn_004d57b5(X86 *RECOMP_CTX c) {
    {   /* 004d57b5 OR byte ptr [ESP + 0xe],0x1 */
        uint32_t ad_ = (c->r[4] + 0xeu);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4d57b5u; recomp_jump(c, 0x4d57bau); return;
}
__attribute__((noinline)) void fn_004d57ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 004d57ba MOV EAX,dword ptr [0xad7800] */
    {   /* 004d57bf CMP byte ptr [EAX + 0x80],0x18 */
        uint32_t ad_ = (c->r[0] + 0x80u);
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
    if (c->eflags_cf) { c->eip = 0x4d57c6u; recomp_jump(c, 0x4d5877u); return; }  /* 004d57c6 JB 0x4d5877 */
    c->eip = 0x4d57c6u; recomp_jump(c, 0x4d57ccu); return;
}
__attribute__((noinline)) void fn_004d57cc(X86 *RECOMP_CTX c) {
    {   /* 004d57cc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x13u);  /* 004d57ce LEA ECX,dword ptr [ESP + 0x13] */
    {   /* 004d57d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004d57d3 MOV ECX,ESI */
    {   /* 004d57d5 CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d57dau);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x4d57d5u; recomp_jump(c, 0x4d57dau); return;
}
__attribute__((noinline)) void fn_004d57da(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 004d57da LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 004d57de PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004d57df MOV ECX,ESI */
    wr8((c->r[4] + 0x14u), (uint8_t)((uint8_t)c->r[3]));  /* 004d57e1 MOV byte ptr [ESP + 0x14],BL */
    wr16((c->r[4] + 0x16u), (uint16_t)((uint16_t)c->r[3]));  /* 004d57e5 MOV word ptr [ESP + 0x16],BX */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[3]));  /* 004d57ea MOV word ptr [ESP + 0x18],BX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 004d57ef MOV dword ptr [ESP + 0x1c],EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 004d57f3 MOV dword ptr [ESP + 0x20],EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 004d57f7 MOV dword ptr [ESP + 0x24],EBX */
    {   /* 004d57fb CALL 0x4d55f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5800u);
        recomp_call(c, 0x4d55f0u);
    }
    c->eip = 0x4d57fbu; recomp_jump(c, 0x4d5800u); return;
}
__attribute__((noinline)) void fn_004d5800(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 004d5800 MOV CL,byte ptr [ESP + 0x14] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 004d5804 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 004d5808 ADD AL,CL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 004d580a MOV CL,byte ptr [ESP + 0xf] */
    {   /* 004d580e CMP AL,CL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5810u; recomp_jump(c, 0x4d5877u); return; }  /* 004d5810 JE 0x4d5877 */
    c->eip = 0x4d5810u; recomp_jump(c, 0x4d5812u); return;
}
__attribute__((noinline)) void fn_004d5812(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 004d5812 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 004d5815 MOVZX EAX,AL */
    c->r[1] = (uint32_t)((uint8_t)c->r[1]);  /* 004d5818 MOVZX ECX,CL */
    {   /* 004d581b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d581c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d581d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[6]);  /* 004d581e MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004d5820 MOV ECX,ESI */
    {   /* 004d5822 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d5828u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d5822u; recomp_jump(c, 0x4d5828u); return;
}
__attribute__((noinline)) void fn_004d5828(X86 *RECOMP_CTX c) {
    {   /* 004d5828 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5829 PUSH 0xa03068 */
        uint32_t v_ = 0xa03068u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d582e CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d5833u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4d582eu; recomp_jump(c, 0x4d5833u); return;
}
__attribute__((noinline)) void fn_004d5833(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x58u)));  /* 004d5833 MOVZX EAX,word ptr [ESP + 0x58] */
    c->r[1] = rd32(0xad7800u);  /* 004d5838 MOV ECX,dword ptr [0xad7800] */
    {   /* 004d583e ADD ESP,0x14 */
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
    {   /* 004d5841 SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    {   /* 004d5844 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5845 CALL 0x44cd90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d584au);
        recomp_call(c, 0x44cd90u);
    }
    c->eip = 0x4d5845u; recomp_jump(c, 0x4d584au); return;
}
__attribute__((noinline)) void fn_004d584a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004d584a MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004d584c MOV ECX,ESI */
    {   /* 004d584e CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d5854u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d584eu; recomp_jump(c, 0x4d5854u); return;
}
__attribute__((noinline)) void fn_004d5854(X86 *RECOMP_CTX c) {
    {   /* 004d5854 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d5856u; recomp_jump(c, 0x4d5959u); return; }  /* 004d5856 JE 0x4d5959 */
    c->eip = 0x4d5856u; recomp_jump(c, 0x4d585cu); return;
}
__attribute__((noinline)) void fn_004d585c(X86 *RECOMP_CTX c) {
    {   /* 004d585c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d585d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d585e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5860 PUSH 0xb482d0 */
        uint32_t v_ = 0xb482d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5865 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d5866 CALL 0x752e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d586bu);
        recomp_call(c, 0x752e90u);
    }
    c->eip = 0x4d5866u; recomp_jump(c, 0x4d586bu); return;
}
__attribute__((noinline)) void fn_004d586b(X86 *RECOMP_CTX c) {
    {   /* 004d586b ADD ESP,0x14 */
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
    {   /* 004d586e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004d586f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004d5870 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004d5871 ADD ESP,0x34 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004d5874 RET 0x4 */
}
__attribute__((noinline)) void fn_004d5877(X86 *RECOMP_CTX c) {
    {   /* 004d5877 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0xfu));  /* 004d5878 MOV dword ptr [ESP + 0x30],0xf */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x1u));  /* 004d5880 MOV byte ptr [ESP + 0x2c],0x1 */
    {   /* 004d5885 CALL 0x498b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d588au);
        recomp_call(c, 0x498b10u);
    }
    c->eip = 0x4d5885u; recomp_jump(c, 0x4d588au); return;
}
__attribute__((noinline)) void fn_004d588a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 004d588a MOV dword ptr [ESP + 0x34],EAX */
    c->r[0] = (uint32_t)(rd8((c->r[4] + 0x12u)));  /* 004d588e MOVZX EAX,byte ptr [ESP + 0x12] */
    {   /* 004d5893 PUSH 0x4d0cb0 */
        uint32_t v_ = 0x4d0cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 004d5898 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 004d589c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d589d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[6]));  /* 004d589e MOV dword ptr [ESP + 0x44],ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 004d58a2 MOV dword ptr [ESP + 0x48],EAX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[3]));  /* 004d58a6 MOV dword ptr [ESP + 0x4c],EBX */
    {   /* 004d58aa CALL 0x6f5680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d58afu);
        recomp_call(c, 0x6f5680u);
    }
    c->eip = 0x4d58aau; recomp_jump(c, 0x4d58afu); return;
}
__attribute__((noinline)) void fn_004d58af(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004d58af MOV EDX,dword ptr [ESI] */
    {   /* 004d58b1 ADD ESP,0x10 */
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
    c->r[1] = c->r[6];  /* 004d58b4 MOV ECX,ESI */
    {   /* 004d58b6 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d58bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d58b6u; recomp_jump(c, 0x4d58bcu); return;
}
__attribute__((noinline)) void fn_004d58bc(X86 *RECOMP_CTX c) {
    {   /* 004d58bc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d58beu; recomp_jump(c, 0x4d591au); return; }  /* 004d58be JE 0x4d591a */
    c->eip = 0x4d58beu; recomp_jump(c, 0x4d58c0u); return;
}
__attribute__((noinline)) void fn_004d58c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004d58c0 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004d58c2 MOV ECX,ESI */
    {   /* 004d58c4 CALL dword ptr [EAX + 0x1a0] */
        uint32_t t_ = rd32((c->r[0] + 0x1a0u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d58cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d58c4u; recomp_jump(c, 0x4d58cau); return;
}
__attribute__((noinline)) void fn_004d58ca(X86 *RECOMP_CTX c) {
    {   /* 004d58ca TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4d58ccu; recomp_jump(c, 0x4d591au); return; }  /* 004d58cc JE 0x4d591a */
    c->eip = 0x4d58ccu; recomp_jump(c, 0x4d58ceu); return;
}
__attribute__((noinline)) void fn_004d58ce(X86 *RECOMP_CTX c) {
    {   /* 004d58ce PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d58d0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d58d1 CALL 0x737500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d58d6u);
        recomp_call(c, 0x737500u);
    }
    c->eip = 0x4d58d1u; recomp_jump(c, 0x4d58d6u); return;
}
__attribute__((noinline)) void fn_004d58d6(X86 *RECOMP_CTX c) {
    {   /* 004d58d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d58d7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d58d9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d58db PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004d58dc CALL 0x6f7db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4d58e1u);
        recomp_call(c, 0x6f7db0u);
    }
    c->eip = 0x4d58dcu; recomp_jump(c, 0x4d58e1u); return;
}
__attribute__((noinline)) void fn_004d58e1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004d58e1 MOV EDX,dword ptr [ESI] */
    {   /* 004d58e3 ADD ESP,0x18 */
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
    c->r[1] = c->r[6];  /* 004d58e6 MOV ECX,ESI */
    {   /* 004d58e8 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x4d58eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4d58e8u; recomp_jump(c, 0x4d58eeu); return;
}
__attribute__((noinline)) void fn_004d58ee(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004d58ee MOV ESI,EAX */
    {   /* 004d58f0 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4d58f2u; recomp_jump(c, 0x4d591au); return; }  /* 004d58f2 JE 0x4d591a */
    c->eip = 0x4d58f2u; recomp_jump(c, 0x4d58f4u); return;
}
bool unit_004d4f77(X86* c, uint32_t va) {
    switch (va) {
    case 0x4d4f77: fn_004d4f77(c); return true;
    case 0x4d4f84: fn_004d4f84(c); return true;
    case 0x4d4f9d: fn_004d4f9d(c); return true;
    case 0x4d4faf: fn_004d4faf(c); return true;
    case 0x4d4fc9: fn_004d4fc9(c); return true;
    case 0x4d4fd4: fn_004d4fd4(c); return true;
    case 0x4d4fdc: fn_004d4fdc(c); return true;
    case 0x4d4fe5: fn_004d4fe5(c); return true;
    case 0x4d4fed: fn_004d4fed(c); return true;
    case 0x4d500a: fn_004d500a(c); return true;
    case 0x4d501d: fn_004d501d(c); return true;
    case 0x4d5025: fn_004d5025(c); return true;
    case 0x4d5030: fn_004d5030(c); return true;
    case 0x4d504b: fn_004d504b(c); return true;
    case 0x4d5056: fn_004d5056(c); return true;
    case 0x4d505b: fn_004d505b(c); return true;
    case 0x4d5063: fn_004d5063(c); return true;
    case 0x4d5072: fn_004d5072(c); return true;
    case 0x4d5086: fn_004d5086(c); return true;
    case 0x4d5091: fn_004d5091(c); return true;
    case 0x4d5094: fn_004d5094(c); return true;
    case 0x4d509b: fn_004d509b(c); return true;
    case 0x4d50a2: fn_004d50a2(c); return true;
    case 0x4d50a6: fn_004d50a6(c); return true;
    case 0x4d50ad: fn_004d50ad(c); return true;
    case 0x4d50b9: fn_004d50b9(c); return true;
    case 0x4d50c0: fn_004d50c0(c); return true;
    case 0x4d50c9: fn_004d50c9(c); return true;
    case 0x4d50ce: fn_004d50ce(c); return true;
    case 0x4d50d6: fn_004d50d6(c); return true;
    case 0x4d50dd: fn_004d50dd(c); return true;
    case 0x4d50f0: fn_004d50f0(c); return true;
    case 0x4d510b: fn_004d510b(c); return true;
    case 0x4d5116: fn_004d5116(c); return true;
    case 0x4d512a: fn_004d512a(c); return true;
    case 0x4d5133: fn_004d5133(c); return true;
    case 0x4d513e: fn_004d513e(c); return true;
    case 0x4d5146: fn_004d5146(c); return true;
    case 0x4d5156: fn_004d5156(c); return true;
    case 0x4d515d: fn_004d515d(c); return true;
    case 0x4d5164: fn_004d5164(c); return true;
    case 0x4d5177: fn_004d5177(c); return true;
    case 0x4d518b: fn_004d518b(c); return true;
    case 0x4d5197: fn_004d5197(c); return true;
    case 0x4d519b: fn_004d519b(c); return true;
    case 0x4d519f: fn_004d519f(c); return true;
    case 0x4d51a6: fn_004d51a6(c); return true;
    case 0x4d51aa: fn_004d51aa(c); return true;
    case 0x4d51bb: fn_004d51bb(c); return true;
    case 0x4d51c7: fn_004d51c7(c); return true;
    case 0x4d51cb: fn_004d51cb(c); return true;
    case 0x4d51d2: fn_004d51d2(c); return true;
    case 0x4d51d6: fn_004d51d6(c); return true;
    case 0x4d51db: fn_004d51db(c); return true;
    case 0x4d51ec: fn_004d51ec(c); return true;
    case 0x4d51fd: fn_004d51fd(c); return true;
    case 0x4d5203: fn_004d5203(c); return true;
    case 0x4d5206: fn_004d5206(c); return true;
    case 0x4d520e: fn_004d520e(c); return true;
    case 0x4d520f: fn_004d520f(c); return true;
    case 0x4d5216: fn_004d5216(c); return true;
    case 0x4d521a: fn_004d521a(c); return true;
    case 0x4d5240: fn_004d5240(c); return true;
    case 0x4d5254: fn_004d5254(c); return true;
    case 0x4d5262: fn_004d5262(c); return true;
    case 0x4d526e: fn_004d526e(c); return true;
    case 0x4d5273: fn_004d5273(c); return true;
    case 0x4d528a: fn_004d528a(c); return true;
    case 0x4d5293: fn_004d5293(c); return true;
    case 0x4d529c: fn_004d529c(c); return true;
    case 0x4d52a4: fn_004d52a4(c); return true;
    case 0x4d52a8: fn_004d52a8(c); return true;
    case 0x4d52af: fn_004d52af(c); return true;
    case 0x4d52b3: fn_004d52b3(c); return true;
    case 0x4d52bb: fn_004d52bb(c); return true;
    case 0x4d52c0: fn_004d52c0(c); return true;
    case 0x4d52cb: fn_004d52cb(c); return true;
    case 0x4d52d2: fn_004d52d2(c); return true;
    case 0x4d52d8: fn_004d52d8(c); return true;
    case 0x4d52e3: fn_004d52e3(c); return true;
    case 0x4d52ee: fn_004d52ee(c); return true;
    case 0x4d52f6: fn_004d52f6(c); return true;
    case 0x4d52fe: fn_004d52fe(c); return true;
    case 0x4d5300: fn_004d5300(c); return true;
    case 0x4d5310: fn_004d5310(c); return true;
    case 0x4d5323: fn_004d5323(c); return true;
    case 0x4d5331: fn_004d5331(c); return true;
    case 0x4d5339: fn_004d5339(c); return true;
    case 0x4d5343: fn_004d5343(c); return true;
    case 0x4d5348: fn_004d5348(c); return true;
    case 0x4d534d: fn_004d534d(c); return true;
    case 0x4d5355: fn_004d5355(c); return true;
    case 0x4d5364: fn_004d5364(c); return true;
    case 0x4d536c: fn_004d536c(c); return true;
    case 0x4d5374: fn_004d5374(c); return true;
    case 0x4d537e: fn_004d537e(c); return true;
    case 0x4d5387: fn_004d5387(c); return true;
    case 0x4d538b: fn_004d538b(c); return true;
    case 0x4d5393: fn_004d5393(c); return true;
    case 0x4d5399: fn_004d5399(c); return true;
    case 0x4d53a0: fn_004d53a0(c); return true;
    case 0x4d53a4: fn_004d53a4(c); return true;
    case 0x4d53aa: fn_004d53aa(c); return true;
    case 0x4d53b4: fn_004d53b4(c); return true;
    case 0x4d53b9: fn_004d53b9(c); return true;
    case 0x4d53bc: fn_004d53bc(c); return true;
    case 0x4d53be: fn_004d53be(c); return true;
    case 0x4d53c0: fn_004d53c0(c); return true;
    case 0x4d53d0: fn_004d53d0(c); return true;
    case 0x4d53e0: fn_004d53e0(c); return true;
    case 0x4d53f3: fn_004d53f3(c); return true;
    case 0x4d53fc: fn_004d53fc(c); return true;
    case 0x4d5417: fn_004d5417(c); return true;
    case 0x4d541e: fn_004d541e(c); return true;
    case 0x4d5425: fn_004d5425(c); return true;
    case 0x4d5429: fn_004d5429(c); return true;
    case 0x4d542e: fn_004d542e(c); return true;
    case 0x4d5435: fn_004d5435(c); return true;
    case 0x4d543a: fn_004d543a(c); return true;
    case 0x4d5442: fn_004d5442(c); return true;
    case 0x4d5453: fn_004d5453(c); return true;
    case 0x4d5458: fn_004d5458(c); return true;
    case 0x4d5466: fn_004d5466(c); return true;
    case 0x4d546a: fn_004d546a(c); return true;
    case 0x4d5473: fn_004d5473(c); return true;
    case 0x4d5488: fn_004d5488(c); return true;
    case 0x4d5497: fn_004d5497(c); return true;
    case 0x4d5498: fn_004d5498(c); return true;
    case 0x4d5499: fn_004d5499(c); return true;
    case 0x4d54c0: fn_004d54c0(c); return true;
    case 0x4d54cb: fn_004d54cb(c); return true;
    case 0x4d54cf: fn_004d54cf(c); return true;
    case 0x4d54d4: fn_004d54d4(c); return true;
    case 0x4d54dd: fn_004d54dd(c); return true;
    case 0x4d54e6: fn_004d54e6(c); return true;
    case 0x4d54f2: fn_004d54f2(c); return true;
    case 0x4d54f9: fn_004d54f9(c); return true;
    case 0x4d5501: fn_004d5501(c); return true;
    case 0x4d550f: fn_004d550f(c); return true;
    case 0x4d5512: fn_004d5512(c); return true;
    case 0x4d5519: fn_004d5519(c); return true;
    case 0x4d5522: fn_004d5522(c); return true;
    case 0x4d5527: fn_004d5527(c); return true;
    case 0x4d5529: fn_004d5529(c); return true;
    case 0x4d5534: fn_004d5534(c); return true;
    case 0x4d553a: fn_004d553a(c); return true;
    case 0x4d5550: fn_004d5550(c); return true;
    case 0x4d555a: fn_004d555a(c); return true;
    case 0x4d5563: fn_004d5563(c); return true;
    case 0x4d556f: fn_004d556f(c); return true;
    case 0x4d5576: fn_004d5576(c); return true;
    case 0x4d5583: fn_004d5583(c); return true;
    case 0x4d5586: fn_004d5586(c); return true;
    case 0x4d5591: fn_004d5591(c); return true;
    case 0x4d5598: fn_004d5598(c); return true;
    case 0x4d559f: fn_004d559f(c); return true;
    case 0x4d55ac: fn_004d55ac(c); return true;
    case 0x4d55b1: fn_004d55b1(c); return true;
    case 0x4d55b8: fn_004d55b8(c); return true;
    case 0x4d55bc: fn_004d55bc(c); return true;
    case 0x4d55c0: fn_004d55c0(c); return true;
    case 0x4d55c7: fn_004d55c7(c); return true;
    case 0x4d55ce: fn_004d55ce(c); return true;
    case 0x4d55d0: fn_004d55d0(c); return true;
    case 0x4d55e1: fn_004d55e1(c); return true;
    case 0x4d55e6: fn_004d55e6(c); return true;
    case 0x4d55f0: fn_004d55f0(c); return true;
    case 0x4d5604: fn_004d5604(c); return true;
    case 0x4d562d: fn_004d562d(c); return true;
    case 0x4d5631: fn_004d5631(c); return true;
    case 0x4d563d: fn_004d563d(c); return true;
    case 0x4d5661: fn_004d5661(c); return true;
    case 0x4d5678: fn_004d5678(c); return true;
    case 0x4d567d: fn_004d567d(c); return true;
    case 0x4d5687: fn_004d5687(c); return true;
    case 0x4d568c: fn_004d568c(c); return true;
    case 0x4d5691: fn_004d5691(c); return true;
    case 0x4d5698: fn_004d5698(c); return true;
    case 0x4d569f: fn_004d569f(c); return true;
    case 0x4d56a6: fn_004d56a6(c); return true;
    case 0x4d56a9: fn_004d56a9(c); return true;
    case 0x4d56b3: fn_004d56b3(c); return true;
    case 0x4d56c0: fn_004d56c0(c); return true;
    case 0x4d56ce: fn_004d56ce(c); return true;
    case 0x4d56db: fn_004d56db(c); return true;
    case 0x4d56f7: fn_004d56f7(c); return true;
    case 0x4d5718: fn_004d5718(c); return true;
    case 0x4d571c: fn_004d571c(c); return true;
    case 0x4d5730: fn_004d5730(c); return true;
    case 0x4d574c: fn_004d574c(c); return true;
    case 0x4d575a: fn_004d575a(c); return true;
    case 0x4d5760: fn_004d5760(c); return true;
    case 0x4d5765: fn_004d5765(c); return true;
    case 0x4d5770: fn_004d5770(c); return true;
    case 0x4d577f: fn_004d577f(c); return true;
    case 0x4d578d: fn_004d578d(c); return true;
    case 0x4d579d: fn_004d579d(c); return true;
    case 0x4d57a1: fn_004d57a1(c); return true;
    case 0x4d57af: fn_004d57af(c); return true;
    case 0x4d57b5: fn_004d57b5(c); return true;
    case 0x4d57ba: fn_004d57ba(c); return true;
    case 0x4d57cc: fn_004d57cc(c); return true;
    case 0x4d57da: fn_004d57da(c); return true;
    case 0x4d5800: fn_004d5800(c); return true;
    case 0x4d5812: fn_004d5812(c); return true;
    case 0x4d5828: fn_004d5828(c); return true;
    case 0x4d5833: fn_004d5833(c); return true;
    case 0x4d584a: fn_004d584a(c); return true;
    case 0x4d5854: fn_004d5854(c); return true;
    case 0x4d585c: fn_004d585c(c); return true;
    case 0x4d586b: fn_004d586b(c); return true;
    case 0x4d5877: fn_004d5877(c); return true;
    case 0x4d588a: fn_004d588a(c); return true;
    case 0x4d58af: fn_004d58af(c); return true;
    case 0x4d58bc: fn_004d58bc(c); return true;
    case 0x4d58c0: fn_004d58c0(c); return true;
    case 0x4d58ca: fn_004d58ca(c); return true;
    case 0x4d58ce: fn_004d58ce(c); return true;
    case 0x4d58d6: fn_004d58d6(c); return true;
    case 0x4d58e1: fn_004d58e1(c); return true;
    case 0x4d58ee: fn_004d58ee(c); return true;
    default: return false;
    }
}
