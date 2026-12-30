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
__attribute__((noinline)) void fn_0041cf60(X86 *RECOMP_CTX c) {
    {   /* 0041cf60 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041cf61 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041cf62 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0041cf63 MOV EBX,ECX */
    {   /* 0041cf65 PUSH 0x9f0c68 */
        uint32_t v_ = 0x9f0c68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 0041cf6a MOV ECX,0xad5b00 */
    {   /* 0041cf6f CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x41cf74u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x41cf6fu; recomp_jump(c, 0x41cf74u); return;
}
__attribute__((noinline)) void fn_0041cf74(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0041cf74 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0041cf77 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041cf79 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41cf7bu; recomp_jump(c, 0x41cfc5u); return; }  /* 0041cf7b JE 0x41cfc5 */
    c->eip = 0x41cf7bu; recomp_jump(c, 0x41cf7du); return;
}
__attribute__((noinline)) void fn_0041cf7d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0041cf7d LEA ECX,dword ptr [ECX] */
    c->eip = 0x41cf7du; recomp_jump(c, 0x41cf80u); return;
}
__attribute__((noinline)) void fn_0041cf80(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0041cf80 MOV ECX,ESI */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x4u))) & 0xffu);  /* 0041cf82 MOV AL,byte ptr [ECX + 0x4] */
    {   /* 0041cf85 CMP AL,0x2 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0041cf87 MOV ESI,dword ptr [ESI + 0x8] */
    if (c->eflags_cf) { c->eip = 0x41cf8au; recomp_jump(c, 0x41cfacu); return; }  /* 0041cf8a JB 0x41cfac */
    c->eip = 0x41cf8au; recomp_jump(c, 0x41cf8cu); return;
}
__attribute__((noinline)) void fn_0041cf8c(X86 *RECOMP_CTX c) {
    {   /* 0041cf8c CMP AL,0x3 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x41cf8eu; recomp_jump(c, 0x41cf98u); return; }  /* 0041cf8e JBE 0x41cf98 */
    c->eip = 0x41cf8eu; recomp_jump(c, 0x41cf90u); return;
}
__attribute__((noinline)) void fn_0041cf90(X86 *RECOMP_CTX c) {
    {   /* 0041cf90 CMP AL,0x8 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41cf92u; recomp_jump(c, 0x41cfacu); return; }  /* 0041cf92 JNE 0x41cfac */
    c->eip = 0x41cf92u; recomp_jump(c, 0x41cf94u); return;
}
__attribute__((noinline)) void fn_0041cf94(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[1];  /* 0041cf94 MOV EDI,ECX */
    c->eip = 0x41cf96u; recomp_jump(c, 0x41cfc1u); return;  /* 0041cf96 JMP 0x41cfc1 */
}
__attribute__((noinline)) void fn_0041cf98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0041cf98 MOV EAX,dword ptr [0xad7800] */
    c->r[2] = rd32((c->r[0] + 0x18u));  /* 0041cf9d MOV EDX,dword ptr [EAX + 0x18] */
    c->r[2] = shr32_f(c, c->r[2], 0x2u);  /* 0041cfa0 SHR EDX,0x2 */
    {   /* 0041cfa3 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41cfa6u; recomp_jump(c, 0x41cfacu); return; }  /* 0041cfa6 JE 0x41cfac */
    c->eip = 0x41cfa6u; recomp_jump(c, 0x41cfa8u); return;
}
__attribute__((noinline)) void fn_0041cfa8(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[1];  /* 0041cfa8 MOV EDI,ECX */
    c->eip = 0x41cfaau; recomp_jump(c, 0x41cfc1u); return;  /* 0041cfaa JMP 0x41cfc1 */
}
__attribute__((noinline)) void fn_0041cfac(X86 *RECOMP_CTX c) {
    {   /* 0041cfac CMP ECX,dword ptr [EBX + 0x4] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[3] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41cfafu; recomp_jump(c, 0x41cfb4u); return; }  /* 0041cfaf JNE 0x41cfb4 */
    c->eip = 0x41cfafu; recomp_jump(c, 0x41cfb1u); return;
}
__attribute__((noinline)) void fn_0041cfb1(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[6]));  /* 0041cfb1 MOV dword ptr [EBX + 0x4],ESI */
    c->eip = 0x41cfb1u; recomp_jump(c, 0x41cfb4u); return;
}
__attribute__((noinline)) void fn_0041cfb4(X86 *RECOMP_CTX c) {
    {   /* 0041cfb4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41cfb6u; recomp_jump(c, 0x41cfbbu); return; }  /* 0041cfb6 JE 0x41cfbb */
    c->eip = 0x41cfb6u; recomp_jump(c, 0x41cfb8u); return;
}
__attribute__((noinline)) void fn_0041cfb8(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0041cfb8 MOV dword ptr [EDI + 0x8],ESI */
    c->eip = 0x41cfb8u; recomp_jump(c, 0x41cfbbu); return;
}
__attribute__((noinline)) void fn_0041cfbb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0041cfbb MOV EAX,dword ptr [ECX] */
    {   /* 0041cfbd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041cfbf CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x41cfc1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41cfbfu; recomp_jump(c, 0x41cfc1u); return;
}
__attribute__((noinline)) void fn_0041cfc1(X86 *RECOMP_CTX c) {
    {   /* 0041cfc1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41cfc3u; recomp_jump(c, 0x41cf80u); return; }  /* 0041cfc3 JNE 0x41cf80 */
    c->eip = 0x41cfc3u; recomp_jump(c, 0x41cfc5u); return;
}
__attribute__((noinline)) void fn_0041cfc5(X86 *RECOMP_CTX c) {
    {   /* 0041cfc5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041cfc6 CALL 0x41ca40 */
        c->r[4] -= 4; wr32(c->r[4], 0x41cfcbu);
        recomp_call(c, 0x41ca40u);
    }
    c->eip = 0x41cfc6u; recomp_jump(c, 0x41cfcbu); return;
}
__attribute__((noinline)) void fn_0041cfcb(X86 *RECOMP_CTX c) {
    {   /* 0041cfcb ADD ESP,0x4 */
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
    {   /* 0041cfce POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041cfcf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = 0xad5b00u;  /* 0041cfd0 MOV ECX,0xad5b00 */
    {   /* 0041cfd5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x41cfd6u; recomp_jump(c, 0x401020u); return;  /* 0041cfd6 JMP 0x401020 */
}
__attribute__((noinline)) void fn_0041cfe0(X86 *RECOMP_CTX c) {
    {   /* 0041cfe0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041cfe1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041cfe2 MOV EDI,ECX */
    {   /* 0041cfe4 PUSH 0x9f0c94 */
        uint32_t v_ = 0x9f0c94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 0041cfe9 MOV ECX,0xad5b00 */
    {   /* 0041cfee CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x41cff3u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x41cfeeu; recomp_jump(c, 0x41cff3u); return;
}
__attribute__((noinline)) void fn_0041cff3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0041cff3 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 0041cff7 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 0041cffa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41cffcu; recomp_jump(c, 0x41d036u); return; }  /* 0041cffc JE 0x41d036 */
    c->eip = 0x41cffcu; recomp_jump(c, 0x41cffeu); return;
}
__attribute__((noinline)) void fn_0041cffe(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0041cffe MOV EDI,EDI */
    c->eip = 0x41cffeu; recomp_jump(c, 0x41d000u); return;
}
__attribute__((noinline)) void fn_0041d000(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0041d000 MOV AL,byte ptr [ESI + 0x4] */
    {   /* 0041d003 CMP AL,0x12 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x12u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d005u; recomp_jump(c, 0x41d047u); return; }  /* 0041d005 JE 0x41d047 */
    c->eip = 0x41d005u; recomp_jump(c, 0x41d007u); return;
}
__attribute__((noinline)) void fn_0041d007(X86 *RECOMP_CTX c) {
    {   /* 0041d007 CMP AL,0x27 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x27u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d009u; recomp_jump(c, 0x41d047u); return; }  /* 0041d009 JE 0x41d047 */
    c->eip = 0x41d009u; recomp_jump(c, 0x41d00bu); return;
}
__attribute__((noinline)) void fn_0041d00b(X86 *RECOMP_CTX c) {
    {   /* 0041d00b CMP AL,0x2a */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d00du; recomp_jump(c, 0x41d02fu); return; }  /* 0041d00d JE 0x41d02f */
    c->eip = 0x41d00du; recomp_jump(c, 0x41d00fu); return;
}
__attribute__((noinline)) void fn_0041d00f(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 0041d00f MOV byte ptr [ESP + 0xc],AL */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041d013 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0041d017 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041d018 MOV ECX,EDI */
    {   /* 0041d01a CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d01fu);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d01au; recomp_jump(c, 0x41d01fu); return;
}
__attribute__((noinline)) void fn_0041d01f(X86 *RECOMP_CTX c) {
    {   /* 0041d01f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d021u; recomp_jump(c, 0x41d047u); return; }  /* 0041d021 JE 0x41d047 */
    c->eip = 0x41d021u; recomp_jump(c, 0x41d023u); return;
}
__attribute__((noinline)) void fn_0041d023(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0041d023 MOV EDX,dword ptr [EAX] */
    {   /* 0041d025 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d026 MOV ECX,EAX */
    {   /* 0041d028 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x41d02bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41d028u; recomp_jump(c, 0x41d02bu); return;
}
__attribute__((noinline)) void fn_0041d02b(X86 *RECOMP_CTX c) {
    {   /* 0041d02b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41d02du; recomp_jump(c, 0x41d047u); return; }  /* 0041d02d JNE 0x41d047 */
    c->eip = 0x41d02du; recomp_jump(c, 0x41d02fu); return;
}
__attribute__((noinline)) void fn_0041d02f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0041d02f MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 0041d032 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41d034u; recomp_jump(c, 0x41d000u); return; }  /* 0041d034 JNE 0x41d000 */
    c->eip = 0x41d034u; recomp_jump(c, 0x41d036u); return;
}
__attribute__((noinline)) void fn_0041d036(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 0041d036 MOV ECX,0xad5b00 */
    {   /* 0041d03b CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d040u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x41d03bu; recomp_jump(c, 0x41d040u); return;
}
__attribute__((noinline)) void fn_0041d040(X86 *RECOMP_CTX c) {
    {   /* 0041d040 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041d041 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041d043 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d044 RET 0x4 */
}
__attribute__((noinline)) void fn_0041d047(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 0041d047 MOV ECX,0xad5b00 */
    {   /* 0041d04c CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d051u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x41d04cu; recomp_jump(c, 0x41d051u); return;
}
__attribute__((noinline)) void fn_0041d051(X86 *RECOMP_CTX c) {
    {   /* 0041d051 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041d052 MOV AL,0x1 */
    {   /* 0041d054 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d055 RET 0x4 */
}
__attribute__((noinline)) void fn_0041d060(X86 *RECOMP_CTX c) {
    {   /* 0041d060 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d061 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d062 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0041d063 MOV EDI,ECX */
    {   /* 0041d065 PUSH 0x9f0cbc */
        uint32_t v_ = 0x9f0cbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 0041d06a MOV ECX,0xad5b00 */
    {   /* 0041d06f CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d074u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x41d06fu; recomp_jump(c, 0x41d074u); return;
}
__attribute__((noinline)) void fn_0041d074(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0041d074 MOV EBX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0041d078 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0041d07b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d07du; recomp_jump(c, 0x41d0b6u); return; }  /* 0041d07d JE 0x41d0b6 */
    c->eip = 0x41d07du; recomp_jump(c, 0x41d07fu); return;
}
__attribute__((noinline)) void fn_0041d07f(X86 *RECOMP_CTX c) {
    ;  /* 0041d07f NOP */
    c->eip = 0x41d07fu; recomp_jump(c, 0x41d080u); return;
}
__attribute__((noinline)) void fn_0041d080(X86 *RECOMP_CTX c) {
    {   /* 0041d080 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041d081 MOV ECX,EDI */
    {   /* 0041d083 CALL 0x41ce60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d088u);
        recomp_call(c, 0x41ce60u);
    }
    c->eip = 0x41d083u; recomp_jump(c, 0x41d088u); return;
}
__attribute__((noinline)) void fn_0041d088(X86 *RECOMP_CTX c) {
    {   /* 0041d088 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d08au; recomp_jump(c, 0x41d0afu); return; }  /* 0041d08a JE 0x41d0af */
    c->eip = 0x41d08au; recomp_jump(c, 0x41d08cu); return;
}
__attribute__((noinline)) void fn_0041d08c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0041d08c MOV AL,byte ptr [ESI + 0x4] */
    wr8((c->r[4] + 0x10u), (uint8_t)((uint8_t)c->r[0]));  /* 0041d08f MOV byte ptr [ESP + 0x10],AL */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0041d093 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0041d097 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041d098 MOV ECX,EDI */
    {   /* 0041d09a CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d09fu);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d09au; recomp_jump(c, 0x41d09fu); return;
}
__attribute__((noinline)) void fn_0041d09f(X86 *RECOMP_CTX c) {
    {   /* 0041d09f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d0a1u; recomp_jump(c, 0x41d10du); return; }  /* 0041d0a1 JE 0x41d10d */
    c->eip = 0x41d0a1u; recomp_jump(c, 0x41d0a3u); return;
}
__attribute__((noinline)) void fn_0041d0a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0041d0a3 MOV EDX,dword ptr [EAX] */
    {   /* 0041d0a5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d0a6 MOV ECX,EAX */
    {   /* 0041d0a8 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x41d0abu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41d0a8u; recomp_jump(c, 0x41d0abu); return;
}
__attribute__((noinline)) void fn_0041d0ab(X86 *RECOMP_CTX c) {
    {   /* 0041d0ab TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41d0adu; recomp_jump(c, 0x41d10du); return; }  /* 0041d0ad JNE 0x41d10d */
    c->eip = 0x41d0adu; recomp_jump(c, 0x41d0afu); return;
}
__attribute__((noinline)) void fn_0041d0af(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0041d0af MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 0041d0b2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41d0b4u; recomp_jump(c, 0x41d080u); return; }  /* 0041d0b4 JNE 0x41d080 */
    c->eip = 0x41d0b4u; recomp_jump(c, 0x41d0b6u); return;
}
__attribute__((noinline)) void fn_0041d0b6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0041d0b6 MOV ECX,EBX */
    {   /* 0041d0b8 CALL 0x41cb60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d0bdu);
        recomp_call(c, 0x41cb60u);
    }
    c->eip = 0x41d0b8u; recomp_jump(c, 0x41d0bdu); return;
}
__attribute__((noinline)) void fn_0041d0bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0041d0bd MOV ECX,EDI */
    c->r[6] = c->r[0];  /* 0041d0bf MOV ESI,EAX */
    {   /* 0041d0c1 CALL 0x41cb60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d0c6u);
        recomp_call(c, 0x41cb60u);
    }
    c->eip = 0x41d0c1u; recomp_jump(c, 0x41d0c6u); return;
}
__attribute__((noinline)) void fn_0041d0c6(X86 *RECOMP_CTX c) {
    {   /* 0041d0c6 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x41d0c8u; recomp_jump(c, 0x41d0fbu); return; }  /* 0041d0c8 JE 0x41d0fb */
    c->eip = 0x41d0c8u; recomp_jump(c, 0x41d0cau); return;
}
__attribute__((noinline)) void fn_0041d0ca(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0041d0ca MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 0041d0cd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d0cfu; recomp_jump(c, 0x41d0fbu); return; }  /* 0041d0cf JE 0x41d0fb */
    c->eip = 0x41d0cfu; recomp_jump(c, 0x41d0d1u); return;
}
__attribute__((noinline)) void fn_0041d0d1(X86 *RECOMP_CTX c) {
    {   /* 0041d0d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0041d0d2 MOV ECX,EDI */
    {   /* 0041d0d4 CALL 0x41ce60 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d0d9u);
        recomp_call(c, 0x41ce60u);
    }
    c->eip = 0x41d0d4u; recomp_jump(c, 0x41d0d9u); return;
}
__attribute__((noinline)) void fn_0041d0d9(X86 *RECOMP_CTX c) {
    {   /* 0041d0d9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d0dbu; recomp_jump(c, 0x41d0f4u); return; }  /* 0041d0db JE 0x41d0f4 */
    c->eip = 0x41d0dbu; recomp_jump(c, 0x41d0ddu); return;
}
__attribute__((noinline)) void fn_0041d0dd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0041d0dd MOV AL,byte ptr [ESI + 0x4] */
    wr8((c->r[4] + 0x10u), (uint8_t)((uint8_t)c->r[0]));  /* 0041d0e0 MOV byte ptr [ESP + 0x10],AL */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0041d0e4 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0041d0e8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0041d0e9 MOV ECX,EBX */
    {   /* 0041d0eb CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d0f0u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d0ebu; recomp_jump(c, 0x41d0f0u); return;
}
__attribute__((noinline)) void fn_0041d0f0(X86 *RECOMP_CTX c) {
    {   /* 0041d0f0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d0f2u; recomp_jump(c, 0x41d10du); return; }  /* 0041d0f2 JE 0x41d10d */
    c->eip = 0x41d0f2u; recomp_jump(c, 0x41d0f4u); return;
}
__attribute__((noinline)) void fn_0041d0f4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0041d0f4 MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 0041d0f7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41d0f9u; recomp_jump(c, 0x41d0d1u); return; }  /* 0041d0f9 JNE 0x41d0d1 */
    c->eip = 0x41d0f9u; recomp_jump(c, 0x41d0fbu); return;
}
__attribute__((noinline)) void fn_0041d0fb(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 0041d0fb MOV ECX,0xad5b00 */
    {   /* 0041d100 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d105u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x41d100u; recomp_jump(c, 0x41d105u); return;
}
__attribute__((noinline)) void fn_0041d105(X86 *RECOMP_CTX c) {
    {   /* 0041d105 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041d106 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041d107 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041d109 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d10a RET 0x4 */
}
__attribute__((noinline)) void fn_0041d10d(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 0041d10d MOV ECX,0xad5b00 */
    {   /* 0041d112 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d117u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x41d112u; recomp_jump(c, 0x41d117u); return;
}
__attribute__((noinline)) void fn_0041d117(X86 *RECOMP_CTX c) {
    {   /* 0041d117 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0041d118 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041d119 MOV AL,0x1 */
    {   /* 0041d11b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d11c RET 0x4 */
}
__attribute__((noinline)) void fn_0041d120(X86 *RECOMP_CTX c) {
    {   /* 0041d120 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d122 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d127u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d122u; recomp_jump(c, 0x41d127u); return;
}
__attribute__((noinline)) void fn_0041d127(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d127 RET */
}
__attribute__((noinline)) void fn_0041d130(X86 *RECOMP_CTX c) {
    {   /* 0041d130 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d132 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d137u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d132u; recomp_jump(c, 0x41d137u); return;
}
__attribute__((noinline)) void fn_0041d137(X86 *RECOMP_CTX c) {
    {   /* 0041d137 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d139u; recomp_jump(c, 0x41d13fu); return; }  /* 0041d139 JE 0x41d13f */
    c->eip = 0x41d139u; recomp_jump(c, 0x41d13bu); return;
}
__attribute__((noinline)) void fn_0041d13b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d13b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d13e RET */
}
__attribute__((noinline)) void fn_0041d13f(X86 *RECOMP_CTX c) {
    {   /* 0041d13f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d141 RET */
}
__attribute__((noinline)) void fn_0041d150(X86 *RECOMP_CTX c) {
    {   /* 0041d150 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d152 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d157u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d152u; recomp_jump(c, 0x41d157u); return;
}
__attribute__((noinline)) void fn_0041d157(X86 *RECOMP_CTX c) {
    {   /* 0041d157 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d159u; recomp_jump(c, 0x41d15fu); return; }  /* 0041d159 JE 0x41d15f */
    c->eip = 0x41d159u; recomp_jump(c, 0x41d15bu); return;
}
__attribute__((noinline)) void fn_0041d15b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d15b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d15e RET */
}
__attribute__((noinline)) void fn_0041d15f(X86 *RECOMP_CTX c) {
    {   /* 0041d15f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d161 RET */
}
__attribute__((noinline)) void fn_0041d170(X86 *RECOMP_CTX c) {
    {   /* 0041d170 PUSH 0x49 */
        uint32_t v_ = 0x49u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d172 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d177u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d172u; recomp_jump(c, 0x41d177u); return;
}
__attribute__((noinline)) void fn_0041d177(X86 *RECOMP_CTX c) {
    {   /* 0041d177 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d179u; recomp_jump(c, 0x41d17fu); return; }  /* 0041d179 JE 0x41d17f */
    c->eip = 0x41d179u; recomp_jump(c, 0x41d17bu); return;
}
__attribute__((noinline)) void fn_0041d17b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d17b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d17e RET */
}
__attribute__((noinline)) void fn_0041d17f(X86 *RECOMP_CTX c) {
    {   /* 0041d17f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d181 RET */
}
__attribute__((noinline)) void fn_0041d190(X86 *RECOMP_CTX c) {
    {   /* 0041d190 PUSH 0x31 */
        uint32_t v_ = 0x31u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d192 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d197u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d192u; recomp_jump(c, 0x41d197u); return;
}
__attribute__((noinline)) void fn_0041d197(X86 *RECOMP_CTX c) {
    {   /* 0041d197 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d199u; recomp_jump(c, 0x41d19fu); return; }  /* 0041d199 JE 0x41d19f */
    c->eip = 0x41d199u; recomp_jump(c, 0x41d19bu); return;
}
__attribute__((noinline)) void fn_0041d19b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d19b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d19e RET */
}
__attribute__((noinline)) void fn_0041d19f(X86 *RECOMP_CTX c) {
    {   /* 0041d19f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d1a1 RET */
}
__attribute__((noinline)) void fn_0041d1b0(X86 *RECOMP_CTX c) {
    {   /* 0041d1b0 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d1b2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d1b7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d1b2u; recomp_jump(c, 0x41d1b7u); return;
}
__attribute__((noinline)) void fn_0041d1b7(X86 *RECOMP_CTX c) {
    {   /* 0041d1b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d1b9u; recomp_jump(c, 0x41d1bfu); return; }  /* 0041d1b9 JE 0x41d1bf */
    c->eip = 0x41d1b9u; recomp_jump(c, 0x41d1bbu); return;
}
__attribute__((noinline)) void fn_0041d1bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d1bb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d1be RET */
}
__attribute__((noinline)) void fn_0041d1bf(X86 *RECOMP_CTX c) {
    {   /* 0041d1bf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d1c1 RET */
}
__attribute__((noinline)) void fn_0041d1d0(X86 *RECOMP_CTX c) {
    {   /* 0041d1d0 PUSH 0x33 */
        uint32_t v_ = 0x33u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d1d2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d1d7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d1d2u; recomp_jump(c, 0x41d1d7u); return;
}
__attribute__((noinline)) void fn_0041d1d7(X86 *RECOMP_CTX c) {
    {   /* 0041d1d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d1d9u; recomp_jump(c, 0x41d1dfu); return; }  /* 0041d1d9 JE 0x41d1df */
    c->eip = 0x41d1d9u; recomp_jump(c, 0x41d1dbu); return;
}
__attribute__((noinline)) void fn_0041d1db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d1db MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d1de RET */
}
__attribute__((noinline)) void fn_0041d1df(X86 *RECOMP_CTX c) {
    {   /* 0041d1df XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d1e1 RET */
}
__attribute__((noinline)) void fn_0041d1f0(X86 *RECOMP_CTX c) {
    {   /* 0041d1f0 PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d1f2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d1f7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d1f2u; recomp_jump(c, 0x41d1f7u); return;
}
__attribute__((noinline)) void fn_0041d1f7(X86 *RECOMP_CTX c) {
    {   /* 0041d1f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d1f9u; recomp_jump(c, 0x41d1ffu); return; }  /* 0041d1f9 JE 0x41d1ff */
    c->eip = 0x41d1f9u; recomp_jump(c, 0x41d1fbu); return;
}
__attribute__((noinline)) void fn_0041d1fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d1fb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d1fe RET */
}
__attribute__((noinline)) void fn_0041d1ff(X86 *RECOMP_CTX c) {
    {   /* 0041d1ff XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d201 RET */
}
__attribute__((noinline)) void fn_0041d210(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0041d210 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041d216 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d218 PUSH 0x975adb */
        uint32_t v_ = 0x975adbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d21d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041d21e MOV dword ptr FS:[0x0],ESP */
    {   /* 0041d225 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d226 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d227 PUSH 0x26 */
        uint32_t v_ = 0x26u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0041d229 MOV ESI,ECX */
    {   /* 0041d22b CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d230u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d22bu; recomp_jump(c, 0x41d230u); return;
}
__attribute__((noinline)) void fn_0041d230(X86 *RECOMP_CTX c) {
    {   /* 0041d230 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0041d232 MOV EDI,dword ptr [ESP + 0x18] */
    if (c->eflags_zf) { c->eip = 0x41d236u; recomp_jump(c, 0x41d23bu); return; }  /* 0041d236 JE 0x41d23b */
    c->eip = 0x41d236u; recomp_jump(c, 0x41d238u); return;
}
__attribute__((noinline)) void fn_0041d238(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0041d238 MOV dword ptr [EAX + 0xc],EDI */
    c->eip = 0x41d238u; recomp_jump(c, 0x41d23bu); return;
}
__attribute__((noinline)) void fn_0041d23b(X86 *RECOMP_CTX c) {
    {   /* 0041d23b PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d23d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d242u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x41d23du; recomp_jump(c, 0x41d242u); return;
}
__attribute__((noinline)) void fn_0041d242(X86 *RECOMP_CTX c) {
    {   /* 0041d242 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0041d245 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0041d249 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041d24b MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x41d253u; recomp_jump(c, 0x41d25fu); return; }  /* 0041d253 JE 0x41d25f */
    c->eip = 0x41d253u; recomp_jump(c, 0x41d255u); return;
}
__attribute__((noinline)) void fn_0041d255(X86 *RECOMP_CTX c) {
    {   /* 0041d255 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0041d256 MOV ECX,EAX */
    {   /* 0041d258 CALL 0x427c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d25du);
        recomp_call(c, 0x427c90u);
    }
    c->eip = 0x41d258u; recomp_jump(c, 0x41d25du); return;
}
__attribute__((noinline)) void fn_0041d25d(X86 *RECOMP_CTX c) {
    c->eip = 0x41d25du; recomp_jump(c, 0x41d261u); return;  /* 0041d25d JMP 0x41d261 */
}
__attribute__((noinline)) void fn_0041d25f(X86 *RECOMP_CTX c) {
    {   /* 0041d25f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41d25fu; recomp_jump(c, 0x41d261u); return;
}
__attribute__((noinline)) void fn_0041d261(X86 *RECOMP_CTX c) {
    {   /* 0041d261 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0041d262 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0041d264 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0041d26c CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d271u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x41d26cu; recomp_jump(c, 0x41d271u); return;
}
__attribute__((noinline)) void fn_0041d271(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041d271 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0041d275 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0041d276 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041d27d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0041d27e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d281 RET 0x4 */
}
__attribute__((noinline)) void fn_0041d290(X86 *RECOMP_CTX c) {
    {   /* 0041d290 PUSH 0x26 */
        uint32_t v_ = 0x26u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d292 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d297u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d292u; recomp_jump(c, 0x41d297u); return;
}
__attribute__((noinline)) void fn_0041d297(X86 *RECOMP_CTX c) {
    {   /* 0041d297 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d299u; recomp_jump(c, 0x41d29fu); return; }  /* 0041d299 JE 0x41d29f */
    c->eip = 0x41d299u; recomp_jump(c, 0x41d29bu); return;
}
__attribute__((noinline)) void fn_0041d29b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d29b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d29e RET */
}
__attribute__((noinline)) void fn_0041d29f(X86 *RECOMP_CTX c) {
    {   /* 0041d29f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d2a1 RET */
}
__attribute__((noinline)) void fn_0041d2b0(X86 *RECOMP_CTX c) {
    {   /* 0041d2b0 PUSH 0x27 */
        uint32_t v_ = 0x27u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d2b2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d2b7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d2b2u; recomp_jump(c, 0x41d2b7u); return;
}
__attribute__((noinline)) void fn_0041d2b7(X86 *RECOMP_CTX c) {
    {   /* 0041d2b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d2b9u; recomp_jump(c, 0x41d2bfu); return; }  /* 0041d2b9 JE 0x41d2bf */
    c->eip = 0x41d2b9u; recomp_jump(c, 0x41d2bbu); return;
}
__attribute__((noinline)) void fn_0041d2bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d2bb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d2be RET */
}
__attribute__((noinline)) void fn_0041d2bf(X86 *RECOMP_CTX c) {
    {   /* 0041d2bf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d2c1 RET */
}
__attribute__((noinline)) void fn_0041d2d0(X86 *RECOMP_CTX c) {
    {   /* 0041d2d0 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d2d2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d2d7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d2d2u; recomp_jump(c, 0x41d2d7u); return;
}
__attribute__((noinline)) void fn_0041d2d7(X86 *RECOMP_CTX c) {
    {   /* 0041d2d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d2d9u; recomp_jump(c, 0x41d2dfu); return; }  /* 0041d2d9 JE 0x41d2df */
    c->eip = 0x41d2d9u; recomp_jump(c, 0x41d2dbu); return;
}
__attribute__((noinline)) void fn_0041d2db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d2db MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d2de RET */
}
__attribute__((noinline)) void fn_0041d2df(X86 *RECOMP_CTX c) {
    {   /* 0041d2df XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d2e1 RET */
}
__attribute__((noinline)) void fn_0041d2f0(X86 *RECOMP_CTX c) {
    {   /* 0041d2f0 PUSH 0x29 */
        uint32_t v_ = 0x29u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d2f2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d2f7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d2f2u; recomp_jump(c, 0x41d2f7u); return;
}
__attribute__((noinline)) void fn_0041d2f7(X86 *RECOMP_CTX c) {
    {   /* 0041d2f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d2f9u; recomp_jump(c, 0x41d2ffu); return; }  /* 0041d2f9 JE 0x41d2ff */
    c->eip = 0x41d2f9u; recomp_jump(c, 0x41d2fbu); return;
}
__attribute__((noinline)) void fn_0041d2fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d2fb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d2fe RET */
}
__attribute__((noinline)) void fn_0041d2ff(X86 *RECOMP_CTX c) {
    {   /* 0041d2ff OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d302 RET */
}
__attribute__((noinline)) void fn_0041d310(X86 *RECOMP_CTX c) {
    {   /* 0041d310 PUSH 0x2b */
        uint32_t v_ = 0x2bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d312 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d317u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d312u; recomp_jump(c, 0x41d317u); return;
}
__attribute__((noinline)) void fn_0041d317(X86 *RECOMP_CTX c) {
    {   /* 0041d317 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d319u; recomp_jump(c, 0x41d31fu); return; }  /* 0041d319 JE 0x41d31f */
    c->eip = 0x41d319u; recomp_jump(c, 0x41d31bu); return;
}
__attribute__((noinline)) void fn_0041d31b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0041d31b FLD float ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d31e RET */
}
__attribute__((noinline)) void fn_0041d31f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0041d31f FLD float ptr [0x9f0cd8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d325 RET */
}
__attribute__((noinline)) void fn_0041d330(X86 *RECOMP_CTX c) {
    {   /* 0041d330 PUSH 0x2c */
        uint32_t v_ = 0x2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d332 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d337u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d332u; recomp_jump(c, 0x41d337u); return;
}
__attribute__((noinline)) void fn_0041d337(X86 *RECOMP_CTX c) {
    {   /* 0041d337 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d339u; recomp_jump(c, 0x41d33fu); return; }  /* 0041d339 JE 0x41d33f */
    c->eip = 0x41d339u; recomp_jump(c, 0x41d33bu); return;
}
__attribute__((noinline)) void fn_0041d33b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xcu))) & 0xffu);  /* 0041d33b MOV AL,byte ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d33e RET */
}
__attribute__((noinline)) void fn_0041d33f(X86 *RECOMP_CTX c) {
    {   /* 0041d33f XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d341 RET */
}
__attribute__((noinline)) void fn_0041d350(X86 *RECOMP_CTX c) {
    {   /* 0041d350 PUSH 0x36 */
        uint32_t v_ = 0x36u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d352 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d357u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d352u; recomp_jump(c, 0x41d357u); return;
}
__attribute__((noinline)) void fn_0041d357(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d357 RET */
}
__attribute__((noinline)) void fn_0041d360(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0xeu))) & 0xffu);  /* 0041d360 MOV DL,byte ptr [ECX + 0xe] */
    {   /* 0041d363 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041d365 TEST DL,0x40 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d368u; recomp_jump(c, 0x41d36cu); return; }  /* 0041d368 JE 0x41d36c */
    c->eip = 0x41d368u; recomp_jump(c, 0x41d36au); return;
}
__attribute__((noinline)) void fn_0041d36a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041d36a MOV AL,0x1 */
    c->eip = 0x41d36au; recomp_jump(c, 0x41d36cu); return;
}
__attribute__((noinline)) void fn_0041d36c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d36c RET */
}
__attribute__((noinline)) void fn_0041d370(X86 *RECOMP_CTX c) {
    {   /* 0041d370 PUSH 0x2a */
        uint32_t v_ = 0x2au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d372 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d377u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d372u; recomp_jump(c, 0x41d377u); return;
}
__attribute__((noinline)) void fn_0041d377(X86 *RECOMP_CTX c) {
    {   /* 0041d377 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d379u; recomp_jump(c, 0x41d380u); return; }  /* 0041d379 JE 0x41d380 */
    c->eip = 0x41d379u; recomp_jump(c, 0x41d37bu); return;
}
__attribute__((noinline)) void fn_0041d37b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[0] + 0xcu))) & 0xffffu);  /* 0041d37b MOV AX,word ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d37f RET */
}
__attribute__((noinline)) void fn_0041d380(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((0x1u) & 0xffffu);  /* 0041d380 MOV AX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d384 RET */
}
__attribute__((noinline)) void fn_0041d390(X86 *RECOMP_CTX c) {
    {   /* 0041d390 PUSH 0x2d */
        uint32_t v_ = 0x2du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d392 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d397u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d392u; recomp_jump(c, 0x41d397u); return;
}
__attribute__((noinline)) void fn_0041d397(X86 *RECOMP_CTX c) {
    {   /* 0041d397 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d399u; recomp_jump(c, 0x41d39fu); return; }  /* 0041d399 JE 0x41d39f */
    c->eip = 0x41d399u; recomp_jump(c, 0x41d39bu); return;
}
__attribute__((noinline)) void fn_0041d39b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0041d39b FLD float ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d39e RET */
}
__attribute__((noinline)) void fn_0041d39f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0041d39f FLD float ptr [0x9f0cd8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d3a5 RET */
}
__attribute__((noinline)) void fn_0041d3b0(X86 *RECOMP_CTX c) {
    {   /* 0041d3b0 PUSH 0x2e */
        uint32_t v_ = 0x2eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d3b2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d3b7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d3b2u; recomp_jump(c, 0x41d3b7u); return;
}
__attribute__((noinline)) void fn_0041d3b7(X86 *RECOMP_CTX c) {
    {   /* 0041d3b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d3b9u; recomp_jump(c, 0x41d3bfu); return; }  /* 0041d3b9 JE 0x41d3bf */
    c->eip = 0x41d3b9u; recomp_jump(c, 0x41d3bbu); return;
}
__attribute__((noinline)) void fn_0041d3bb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0041d3bb FLD float ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d3be RET */
}
__attribute__((noinline)) void fn_0041d3bf(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0041d3bf FLD float ptr [0x9f0cd8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d3c5 RET */
}
__attribute__((noinline)) void fn_0041d3d0(X86 *RECOMP_CTX c) {
    {   /* 0041d3d0 PUSH 0x2f */
        uint32_t v_ = 0x2fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d3d2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d3d7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d3d2u; recomp_jump(c, 0x41d3d7u); return;
}
__attribute__((noinline)) void fn_0041d3d7(X86 *RECOMP_CTX c) {
    {   /* 0041d3d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d3d9u; recomp_jump(c, 0x41d3e0u); return; }  /* 0041d3d9 JE 0x41d3e0 */
    c->eip = 0x41d3d9u; recomp_jump(c, 0x41d3dbu); return;
}
__attribute__((noinline)) void fn_0041d3db(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0xcu)));  /* 0041d3db MOVSX EAX,byte ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d3df RET */
}
__attribute__((noinline)) void fn_0041d3e0(X86 *RECOMP_CTX c) {
    {   /* 0041d3e0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d3e2 RET */
}
__attribute__((noinline)) void fn_0041d3f0(X86 *RECOMP_CTX c) {
    {   /* 0041d3f0 PUSH 0x48 */
        uint32_t v_ = 0x48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d3f2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d3f7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d3f2u; recomp_jump(c, 0x41d3f7u); return;
}
__attribute__((noinline)) void fn_0041d3f7(X86 *RECOMP_CTX c) {
    {   /* 0041d3f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d3f9u; recomp_jump(c, 0x41d3ffu); return; }  /* 0041d3f9 JE 0x41d3ff */
    c->eip = 0x41d3f9u; recomp_jump(c, 0x41d3fbu); return;
}
__attribute__((noinline)) void fn_0041d3fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d3fb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d3fe RET */
}
__attribute__((noinline)) void fn_0041d3ff(X86 *RECOMP_CTX c) {
    {   /* 0041d3ff XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d401 RET */
}
__attribute__((noinline)) void fn_0041d410(X86 *RECOMP_CTX c) {
    {   /* 0041d410 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d412 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d417u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d412u; recomp_jump(c, 0x41d417u); return;
}
__attribute__((noinline)) void fn_0041d417(X86 *RECOMP_CTX c) {
    {   /* 0041d417 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d419u; recomp_jump(c, 0x41d41fu); return; }  /* 0041d419 JE 0x41d41f */
    c->eip = 0x41d419u; recomp_jump(c, 0x41d41bu); return;
}
__attribute__((noinline)) void fn_0041d41b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d41b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d41e RET */
}
__attribute__((noinline)) void fn_0041d41f(X86 *RECOMP_CTX c) {
    {   /* 0041d41f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d421 RET */
}
__attribute__((noinline)) void fn_0041d430(X86 *RECOMP_CTX c) {
    {   /* 0041d430 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d432 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d437u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d432u; recomp_jump(c, 0x41d437u); return;
}
__attribute__((noinline)) void fn_0041d437(X86 *RECOMP_CTX c) {
    {   /* 0041d437 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d439u; recomp_jump(c, 0x41d43fu); return; }  /* 0041d439 JE 0x41d43f */
    c->eip = 0x41d439u; recomp_jump(c, 0x41d43bu); return;
}
__attribute__((noinline)) void fn_0041d43b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0041d43b MOV EAX,dword ptr [EAX + 0x10] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d43e RET */
}
__attribute__((noinline)) void fn_0041d43f(X86 *RECOMP_CTX c) {
    {   /* 0041d43f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d441 RET */
}
__attribute__((noinline)) void fn_0041d450(X86 *RECOMP_CTX c) {
    {   /* 0041d450 PUSH 0x37 */
        uint32_t v_ = 0x37u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d452 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d457u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d452u; recomp_jump(c, 0x41d457u); return;
}
__attribute__((noinline)) void fn_0041d457(X86 *RECOMP_CTX c) {
    {   /* 0041d457 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d459u; recomp_jump(c, 0x41d45fu); return; }  /* 0041d459 JE 0x41d45f */
    c->eip = 0x41d459u; recomp_jump(c, 0x41d45bu); return;
}
__attribute__((noinline)) void fn_0041d45b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0041d45b FLD float ptr [EAX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d45e RET */
}
__attribute__((noinline)) void fn_0041d45f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0041d45f FLD float ptr [0x9eb4e0] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d465 RET */
}
__attribute__((noinline)) void fn_0041d470(X86 *RECOMP_CTX c) {
    {   /* 0041d470 PUSH 0x5b */
        uint32_t v_ = 0x5bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d472 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d477u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d472u; recomp_jump(c, 0x41d477u); return;
}
__attribute__((noinline)) void fn_0041d477(X86 *RECOMP_CTX c) {
    {   /* 0041d477 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d479u; recomp_jump(c, 0x41d482u); return; }  /* 0041d479 JE 0x41d482 */
    c->eip = 0x41d479u; recomp_jump(c, 0x41d47bu); return;
}
__attribute__((noinline)) void fn_0041d47b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0041d47b MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0041d47e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41d480u; recomp_jump(c, 0x41d484u); return; }  /* 0041d480 JNE 0x41d484 */
    c->eip = 0x41d480u; recomp_jump(c, 0x41d482u); return;
}
__attribute__((noinline)) void fn_0041d482(X86 *RECOMP_CTX c) {
    {   /* 0041d482 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41d482u; recomp_jump(c, 0x41d484u); return;
}
__attribute__((noinline)) void fn_0041d484(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d484 RET */
}
__attribute__((noinline)) void fn_0041d490(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0xcu))) & 0xffu);  /* 0041d490 MOV AL,byte ptr [ECX + 0xc] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x5u)) & 0xffu);  /* 0041d493 SHR AL,0x5 */
    {   /* 0041d496 AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d498 RET */
}
__attribute__((noinline)) void fn_0041d4a0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0041d4a0 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0041d4a4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41d4a6u; recomp_jump(c, 0x41d4b3u); return; }  /* 0041d4a6 JE 0x41d4b3 */
    c->eip = 0x41d4a6u; recomp_jump(c, 0x41d4a8u); return;
}
__attribute__((noinline)) void fn_0041d4a8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0xbu))) & 0xffu);  /* 0041d4a8 MOV AL,byte ptr [ECX + 0xb] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x4u)) & 0xffu);  /* 0041d4ab SHR AL,0x4 */
    {   /* 0041d4ae AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d4b0 RET 0x4 */
}
__attribute__((noinline)) void fn_0041d4b3(X86 *RECOMP_CTX c) {
    {   /* 0041d4b3 TEST byte ptr [ECX + 0xb],0x18 */
        uint32_t r_ = (rd8((c->r[1] + 0xbu)) & 0x18u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41d4b7u; recomp_jump(c, 0x41d4beu); return; }  /* 0041d4b7 JNE 0x41d4be */
    c->eip = 0x41d4b7u; recomp_jump(c, 0x41d4b9u); return;
}
__attribute__((noinline)) void fn_0041d4b9(X86 *RECOMP_CTX c) {
    {   /* 0041d4b9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d4bb RET 0x4 */
}
__attribute__((noinline)) void fn_0041d4be(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0041d4be MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0041d4c0 RET 0x4 */
}
__attribute__((noinline)) void fn_0041d4d0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x10u))) & 0xffu);  /* 0041d4d0 MOV AL,byte ptr [ECX + 0x10] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x7u)) & 0xffu);  /* 0041d4d3 SHR AL,0x7 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041d4d6 RET */
}
__attribute__((noinline)) void fn_0041d4e0(X86 *RECOMP_CTX c) {
    {   /* 0041d4e0 PUSH 0x52 */
        uint32_t v_ = 0x52u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041d4e2 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x41d4e7u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x41d4e2u; recomp_jump(c, 0x41d4e7u); return;
}
bool unit_0041cf60(X86* c, uint32_t va) {
    switch (va) {
    case 0x41cf60: fn_0041cf60(c); return true;
    case 0x41cf74: fn_0041cf74(c); return true;
    case 0x41cf7d: fn_0041cf7d(c); return true;
    case 0x41cf80: fn_0041cf80(c); return true;
    case 0x41cf8c: fn_0041cf8c(c); return true;
    case 0x41cf90: fn_0041cf90(c); return true;
    case 0x41cf94: fn_0041cf94(c); return true;
    case 0x41cf98: fn_0041cf98(c); return true;
    case 0x41cfa8: fn_0041cfa8(c); return true;
    case 0x41cfac: fn_0041cfac(c); return true;
    case 0x41cfb1: fn_0041cfb1(c); return true;
    case 0x41cfb4: fn_0041cfb4(c); return true;
    case 0x41cfb8: fn_0041cfb8(c); return true;
    case 0x41cfbb: fn_0041cfbb(c); return true;
    case 0x41cfc1: fn_0041cfc1(c); return true;
    case 0x41cfc5: fn_0041cfc5(c); return true;
    case 0x41cfcb: fn_0041cfcb(c); return true;
    case 0x41cfe0: fn_0041cfe0(c); return true;
    case 0x41cff3: fn_0041cff3(c); return true;
    case 0x41cffe: fn_0041cffe(c); return true;
    case 0x41d000: fn_0041d000(c); return true;
    case 0x41d007: fn_0041d007(c); return true;
    case 0x41d00b: fn_0041d00b(c); return true;
    case 0x41d00f: fn_0041d00f(c); return true;
    case 0x41d01f: fn_0041d01f(c); return true;
    case 0x41d023: fn_0041d023(c); return true;
    case 0x41d02b: fn_0041d02b(c); return true;
    case 0x41d02f: fn_0041d02f(c); return true;
    case 0x41d036: fn_0041d036(c); return true;
    case 0x41d040: fn_0041d040(c); return true;
    case 0x41d047: fn_0041d047(c); return true;
    case 0x41d051: fn_0041d051(c); return true;
    case 0x41d060: fn_0041d060(c); return true;
    case 0x41d074: fn_0041d074(c); return true;
    case 0x41d07f: fn_0041d07f(c); return true;
    case 0x41d080: fn_0041d080(c); return true;
    case 0x41d088: fn_0041d088(c); return true;
    case 0x41d08c: fn_0041d08c(c); return true;
    case 0x41d09f: fn_0041d09f(c); return true;
    case 0x41d0a3: fn_0041d0a3(c); return true;
    case 0x41d0ab: fn_0041d0ab(c); return true;
    case 0x41d0af: fn_0041d0af(c); return true;
    case 0x41d0b6: fn_0041d0b6(c); return true;
    case 0x41d0bd: fn_0041d0bd(c); return true;
    case 0x41d0c6: fn_0041d0c6(c); return true;
    case 0x41d0ca: fn_0041d0ca(c); return true;
    case 0x41d0d1: fn_0041d0d1(c); return true;
    case 0x41d0d9: fn_0041d0d9(c); return true;
    case 0x41d0dd: fn_0041d0dd(c); return true;
    case 0x41d0f0: fn_0041d0f0(c); return true;
    case 0x41d0f4: fn_0041d0f4(c); return true;
    case 0x41d0fb: fn_0041d0fb(c); return true;
    case 0x41d105: fn_0041d105(c); return true;
    case 0x41d10d: fn_0041d10d(c); return true;
    case 0x41d117: fn_0041d117(c); return true;
    case 0x41d120: fn_0041d120(c); return true;
    case 0x41d127: fn_0041d127(c); return true;
    case 0x41d130: fn_0041d130(c); return true;
    case 0x41d137: fn_0041d137(c); return true;
    case 0x41d13b: fn_0041d13b(c); return true;
    case 0x41d13f: fn_0041d13f(c); return true;
    case 0x41d150: fn_0041d150(c); return true;
    case 0x41d157: fn_0041d157(c); return true;
    case 0x41d15b: fn_0041d15b(c); return true;
    case 0x41d15f: fn_0041d15f(c); return true;
    case 0x41d170: fn_0041d170(c); return true;
    case 0x41d177: fn_0041d177(c); return true;
    case 0x41d17b: fn_0041d17b(c); return true;
    case 0x41d17f: fn_0041d17f(c); return true;
    case 0x41d190: fn_0041d190(c); return true;
    case 0x41d197: fn_0041d197(c); return true;
    case 0x41d19b: fn_0041d19b(c); return true;
    case 0x41d19f: fn_0041d19f(c); return true;
    case 0x41d1b0: fn_0041d1b0(c); return true;
    case 0x41d1b7: fn_0041d1b7(c); return true;
    case 0x41d1bb: fn_0041d1bb(c); return true;
    case 0x41d1bf: fn_0041d1bf(c); return true;
    case 0x41d1d0: fn_0041d1d0(c); return true;
    case 0x41d1d7: fn_0041d1d7(c); return true;
    case 0x41d1db: fn_0041d1db(c); return true;
    case 0x41d1df: fn_0041d1df(c); return true;
    case 0x41d1f0: fn_0041d1f0(c); return true;
    case 0x41d1f7: fn_0041d1f7(c); return true;
    case 0x41d1fb: fn_0041d1fb(c); return true;
    case 0x41d1ff: fn_0041d1ff(c); return true;
    case 0x41d210: fn_0041d210(c); return true;
    case 0x41d230: fn_0041d230(c); return true;
    case 0x41d238: fn_0041d238(c); return true;
    case 0x41d23b: fn_0041d23b(c); return true;
    case 0x41d242: fn_0041d242(c); return true;
    case 0x41d255: fn_0041d255(c); return true;
    case 0x41d25d: fn_0041d25d(c); return true;
    case 0x41d25f: fn_0041d25f(c); return true;
    case 0x41d261: fn_0041d261(c); return true;
    case 0x41d271: fn_0041d271(c); return true;
    case 0x41d290: fn_0041d290(c); return true;
    case 0x41d297: fn_0041d297(c); return true;
    case 0x41d29b: fn_0041d29b(c); return true;
    case 0x41d29f: fn_0041d29f(c); return true;
    case 0x41d2b0: fn_0041d2b0(c); return true;
    case 0x41d2b7: fn_0041d2b7(c); return true;
    case 0x41d2bb: fn_0041d2bb(c); return true;
    case 0x41d2bf: fn_0041d2bf(c); return true;
    case 0x41d2d0: fn_0041d2d0(c); return true;
    case 0x41d2d7: fn_0041d2d7(c); return true;
    case 0x41d2db: fn_0041d2db(c); return true;
    case 0x41d2df: fn_0041d2df(c); return true;
    case 0x41d2f0: fn_0041d2f0(c); return true;
    case 0x41d2f7: fn_0041d2f7(c); return true;
    case 0x41d2fb: fn_0041d2fb(c); return true;
    case 0x41d2ff: fn_0041d2ff(c); return true;
    case 0x41d310: fn_0041d310(c); return true;
    case 0x41d317: fn_0041d317(c); return true;
    case 0x41d31b: fn_0041d31b(c); return true;
    case 0x41d31f: fn_0041d31f(c); return true;
    case 0x41d330: fn_0041d330(c); return true;
    case 0x41d337: fn_0041d337(c); return true;
    case 0x41d33b: fn_0041d33b(c); return true;
    case 0x41d33f: fn_0041d33f(c); return true;
    case 0x41d350: fn_0041d350(c); return true;
    case 0x41d357: fn_0041d357(c); return true;
    case 0x41d360: fn_0041d360(c); return true;
    case 0x41d36a: fn_0041d36a(c); return true;
    case 0x41d36c: fn_0041d36c(c); return true;
    case 0x41d370: fn_0041d370(c); return true;
    case 0x41d377: fn_0041d377(c); return true;
    case 0x41d37b: fn_0041d37b(c); return true;
    case 0x41d380: fn_0041d380(c); return true;
    case 0x41d390: fn_0041d390(c); return true;
    case 0x41d397: fn_0041d397(c); return true;
    case 0x41d39b: fn_0041d39b(c); return true;
    case 0x41d39f: fn_0041d39f(c); return true;
    case 0x41d3b0: fn_0041d3b0(c); return true;
    case 0x41d3b7: fn_0041d3b7(c); return true;
    case 0x41d3bb: fn_0041d3bb(c); return true;
    case 0x41d3bf: fn_0041d3bf(c); return true;
    case 0x41d3d0: fn_0041d3d0(c); return true;
    case 0x41d3d7: fn_0041d3d7(c); return true;
    case 0x41d3db: fn_0041d3db(c); return true;
    case 0x41d3e0: fn_0041d3e0(c); return true;
    case 0x41d3f0: fn_0041d3f0(c); return true;
    case 0x41d3f7: fn_0041d3f7(c); return true;
    case 0x41d3fb: fn_0041d3fb(c); return true;
    case 0x41d3ff: fn_0041d3ff(c); return true;
    case 0x41d410: fn_0041d410(c); return true;
    case 0x41d417: fn_0041d417(c); return true;
    case 0x41d41b: fn_0041d41b(c); return true;
    case 0x41d41f: fn_0041d41f(c); return true;
    case 0x41d430: fn_0041d430(c); return true;
    case 0x41d437: fn_0041d437(c); return true;
    case 0x41d43b: fn_0041d43b(c); return true;
    case 0x41d43f: fn_0041d43f(c); return true;
    case 0x41d450: fn_0041d450(c); return true;
    case 0x41d457: fn_0041d457(c); return true;
    case 0x41d45b: fn_0041d45b(c); return true;
    case 0x41d45f: fn_0041d45f(c); return true;
    case 0x41d470: fn_0041d470(c); return true;
    case 0x41d477: fn_0041d477(c); return true;
    case 0x41d47b: fn_0041d47b(c); return true;
    case 0x41d482: fn_0041d482(c); return true;
    case 0x41d484: fn_0041d484(c); return true;
    case 0x41d490: fn_0041d490(c); return true;
    case 0x41d4a0: fn_0041d4a0(c); return true;
    case 0x41d4a8: fn_0041d4a8(c); return true;
    case 0x41d4b3: fn_0041d4b3(c); return true;
    case 0x41d4b9: fn_0041d4b9(c); return true;
    case 0x41d4be: fn_0041d4be(c); return true;
    case 0x41d4d0: fn_0041d4d0(c); return true;
    case 0x41d4e0: fn_0041d4e0(c); return true;
    default: return false;
    }
}
