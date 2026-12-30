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
__attribute__((noinline)) void fn_0063537b(X86 *RECOMP_CTX c) {
    {   /* 0063537b FCOMP float ptr [0xaddbe8] */
        fcom(c, ST(c, 0), (double)rdf32(0xaddbe8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00635381 FNSTSW AX */
    {   /* 00635383 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x635386u; recomp_jump(c, 0x635395u); return; }  /* 00635386 JNE 0x635395 */
    c->eip = 0x635386u; recomp_jump(c, 0x635388u); return;
}
__attribute__((noinline)) void fn_00635388(X86 *RECOMP_CTX c) {
    {   /* 00635388 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63538au; recomp_jump(c, 0x635395u); return; }  /* 0063538a JE 0x635395 */
    c->eip = 0x63538au; recomp_jump(c, 0x63538cu); return;
}
__attribute__((noinline)) void fn_0063538c(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 0063538c MOV byte ptr [ESP + 0x1c],0x1 */
    c->eip = 0x635391u; recomp_jump(c, 0x635395u); return;  /* 00635391 JMP 0x635395 */
}
__attribute__((noinline)) void fn_00635393(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00635393 FSTP ST0 */
    c->eip = 0x635393u; recomp_jump(c, 0x635395u); return;
}
__attribute__((noinline)) void fn_00635395(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1cu));  /* 00635395 MOV EAX,dword ptr [EBX + 0x1c] */
    c->r[0] = shr32_f(c, c->r[0], 0x17u);  /* 00635398 SHR EAX,0x17 */
    {   /* 0063539b TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63539du; recomp_jump(c, 0x6353abu); return; }  /* 0063539d JNE 0x6353ab */
    c->eip = 0x63539du; recomp_jump(c, 0x63539fu); return;
}
__attribute__((noinline)) void fn_0063539f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 0063539f MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 006353a3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6353a5u; recomp_jump(c, 0x63551au); return; }  /* 006353a5 JE 0x63551a */
    c->eip = 0x6353a5u; recomp_jump(c, 0x6353abu); return;
}
__attribute__((noinline)) void fn_006353ab(X86 *RECOMP_CTX c) {
    {   /* 006353ab TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6353adu; recomp_jump(c, 0x6354dfu); return; }  /* 006353ad JE 0x6354df */
    c->eip = 0x6353adu; recomp_jump(c, 0x6353b3u); return;
}
__attribute__((noinline)) void fn_006353b3(X86 *RECOMP_CTX c) {
    {   /* 006353b3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6353b5u; recomp_jump(c, 0x6354dfu); return; }  /* 006353b5 JE 0x6354df */
    c->eip = 0x6353b5u; recomp_jump(c, 0x6353bbu); return;
}
__attribute__((noinline)) void fn_006353bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x58u));  /* 006353bb MOV EAX,dword ptr [EBP + 0x58] */
    {   /* 006353be TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6353c0u; recomp_jump(c, 0x6354dfu); return; }  /* 006353c0 JE 0x6354df */
    c->eip = 0x6353c0u; recomp_jump(c, 0x6353c6u); return;
}
__attribute__((noinline)) void fn_006353c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 006353c6 MOV EDX,dword ptr [EBP] */
    {   /* 006353c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 006353cb MOV ECX,EBP */
    {   /* 006353cd CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x6353d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6353cdu; recomp_jump(c, 0x6353d3u); return;
}
__attribute__((noinline)) void fn_006353d3(X86 *RECOMP_CTX c) {
    {   /* 006353d3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6353d5u; recomp_jump(c, 0x6354dfu); return; }  /* 006353d5 JNE 0x6354df */
    c->eip = 0x6353d5u; recomp_jump(c, 0x6353dbu); return;
}
__attribute__((noinline)) void fn_006353db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 006353db MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 006353de MOV ECX,EBP */
    {   /* 006353e0 CALL dword ptr [EAX + 0x388] */
        uint32_t t_ = rd32((c->r[0] + 0x388u));
        c->r[4] -= 4; wr32(c->r[4], 0x6353e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6353e0u; recomp_jump(c, 0x6353e6u); return;
}
__attribute__((noinline)) void fn_006353e6(X86 *RECOMP_CTX c) {
    {   /* 006353e6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6353e8u; recomp_jump(c, 0x6354dfu); return; }  /* 006353e8 JNE 0x6354df */
    c->eip = 0x6353e8u; recomp_jump(c, 0x6353eeu); return;
}
__attribute__((noinline)) void fn_006353ee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006353ee MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006353f0 MOV ECX,ESI */
    {   /* 006353f2 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x6353f8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6353f2u; recomp_jump(c, 0x6353f8u); return;
}
__attribute__((noinline)) void fn_006353f8(X86 *RECOMP_CTX c) {
    {   /* 006353f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x44u);  /* 006353f9 LEA ECX,dword ptr [EDI + 0x44] */
    {   /* 006353fc CALL 0x420570 */
        c->r[4] -= 4; wr32(c->r[4], 0x635401u);
        recomp_call(c, 0x420570u);
    }
    c->eip = 0x6353fcu; recomp_jump(c, 0x635401u); return;
}
__attribute__((noinline)) void fn_00635401(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00635401 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 00635404 MOV EAX,dword ptr [ECX] */
    {   /* 00635406 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x635409u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x635406u; recomp_jump(c, 0x635409u); return;
}
__attribute__((noinline)) void fn_00635409(X86 *RECOMP_CTX c) {
    {   /* 00635409 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x63540cu; recomp_jump(c, 0x63541du); return; }  /* 0063540c JNE 0x63541d */
    c->eip = 0x63540cu; recomp_jump(c, 0x63540eu); return;
}
__attribute__((noinline)) void fn_0063540e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x58u));  /* 0063540e MOV ECX,dword ptr [EBP + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 00635411 MOV EDX,dword ptr [ECX] */
    {   /* 00635413 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x635416u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x635413u; recomp_jump(c, 0x635416u); return;
}
__attribute__((noinline)) void fn_00635416(X86 *RECOMP_CTX c) {
    {   /* 00635416 CMP EAX,0x3 */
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
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00635419 MOV BL,0x1 */
    if (c->eflags_zf) { c->eip = 0x63541bu; recomp_jump(c, 0x635421u); return; }  /* 0063541b JE 0x635421 */
    c->eip = 0x63541bu; recomp_jump(c, 0x63541du); return;
}
__attribute__((noinline)) void fn_0063541d(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0063541d MOV BL,byte ptr [ESP + 0x12] */
    c->eip = 0x63541du; recomp_jump(c, 0x635421u); return;
}
__attribute__((noinline)) void fn_00635421(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00635421 MOV ECX,EDI */
    {   /* 00635423 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x635428u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x635423u; recomp_jump(c, 0x635428u); return;
}
__attribute__((noinline)) void fn_00635428(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00635428 MOV ECX,ESI */
    c->r[5] = c->r[0];  /* 0063542a MOV EBP,EAX */
    {   /* 0063542c CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x635431u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x63542cu; recomp_jump(c, 0x635431u); return;
}
__attribute__((noinline)) void fn_00635431(X86 *RECOMP_CTX c) {
    {   /* 00635431 CMP EBP,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x635433u; recomp_jump(c, 0x63551au); return; }  /* 00635433 JNE 0x63551a */
    c->eip = 0x635433u; recomp_jump(c, 0x635439u); return;
}
__attribute__((noinline)) void fn_00635439(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00635439 MOV EAX,dword ptr [EDI] */
    {   /* 0063543b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063543d MOV ECX,EDI */
    {   /* 0063543f CALL dword ptr [EAX + 0x198] */
        uint32_t t_ = rd32((c->r[0] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x635445u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63543fu; recomp_jump(c, 0x635445u); return;
}
__attribute__((noinline)) void fn_00635445(X86 *RECOMP_CTX c) {
    {   /* 00635445 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x635447u; recomp_jump(c, 0x63551au); return; }  /* 00635447 JNE 0x63551a */
    c->eip = 0x635447u; recomp_jump(c, 0x63544du); return;
}
__attribute__((noinline)) void fn_0063544d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0063544d MOV ECX,dword ptr [EDI + 0x8] */
    c->r[1] = shr32_f(c, c->r[1], 0xbu);  /* 00635450 SHR ECX,0xb */
    {   /* 00635453 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x635456u; recomp_jump(c, 0x63551au); return; }  /* 00635456 JNE 0x63551a */
    c->eip = 0x635456u; recomp_jump(c, 0x63545cu); return;
}
__attribute__((noinline)) void fn_0063545c(X86 *RECOMP_CTX c) {
    {   /* 0063545c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063545e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063545f MOV ECX,EDI */
    {   /* 00635461 CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x635466u);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x635461u; recomp_jump(c, 0x635466u); return;
}
__attribute__((noinline)) void fn_00635466(X86 *RECOMP_CTX c) {
    {   /* 00635466 FCOMP float ptr [0xadcc18] */
        fcom(c, ST(c, 0), (double)rdf32(0xadcc18u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0063546c FNSTSW AX */
    {   /* 0063546e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x635471u; recomp_jump(c, 0x63547bu); return; }  /* 00635471 JNP 0x63547b */
    c->eip = 0x635471u; recomp_jump(c, 0x635473u); return;
}
__attribute__((noinline)) void fn_00635473(X86 *RECOMP_CTX c) {
    {   /* 00635473 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x635475u; recomp_jump(c, 0x63551au); return; }  /* 00635475 JE 0x63551a */
    c->eip = 0x635475u; recomp_jump(c, 0x63547bu); return;
}
__attribute__((noinline)) void fn_0063547b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0063547b MOV EBX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32(c->r[3]);  /* 0063547f MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 00635481 MOV ECX,EBX */
    {   /* 00635483 CALL dword ptr [EDX + 0x408] */
        uint32_t t_ = rd32((c->r[2] + 0x408u));
        c->r[4] -= 4; wr32(c->r[4], 0x635489u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x635483u; recomp_jump(c, 0x635489u); return;
}
__attribute__((noinline)) void fn_00635489(X86 *RECOMP_CTX c) {
    {   /* 00635489 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63548bu; recomp_jump(c, 0x6354c7u); return; }  /* 0063548b JE 0x6354c7 */
    c->eip = 0x63548bu; recomp_jump(c, 0x63548du); return;
}
__attribute__((noinline)) void fn_0063548d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0063548d MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0063548f MOV ECX,EBX */
    {   /* 00635491 CALL dword ptr [EAX + 0x408] */
        uint32_t t_ = rd32((c->r[0] + 0x408u));
        c->r[4] -= 4; wr32(c->r[4], 0x635497u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x635491u; recomp_jump(c, 0x635497u); return;
}
__attribute__((noinline)) void fn_00635497(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00635497 MOV ECX,EAX */
    {   /* 00635499 CALL 0x673c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x63549eu);
        recomp_call(c, 0x673c70u);
    }
    c->eip = 0x635499u; recomp_jump(c, 0x63549eu); return;
}
__attribute__((noinline)) void fn_0063549e(X86 *RECOMP_CTX c) {
    {   /* 0063549e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6354a0u; recomp_jump(c, 0x6354c7u); return; }  /* 006354a0 JE 0x6354c7 */
    c->eip = 0x6354a0u; recomp_jump(c, 0x6354a2u); return;
}
__attribute__((noinline)) void fn_006354a2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 006354a2 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 006354a4 MOV ECX,EBX */
    {   /* 006354a6 CALL dword ptr [EDX + 0x408] */
        uint32_t t_ = rd32((c->r[2] + 0x408u));
        c->r[4] -= 4; wr32(c->r[4], 0x6354acu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6354a6u; recomp_jump(c, 0x6354acu); return;
}
__attribute__((noinline)) void fn_006354ac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006354ac MOV ECX,EAX */
    {   /* 006354ae CALL 0x673c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x6354b3u);
        recomp_call(c, 0x673c70u);
    }
    c->eip = 0x6354aeu; recomp_jump(c, 0x6354b3u); return;
}
__attribute__((noinline)) void fn_006354b3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006354b3 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 006354b5 MOV ECX,EAX */
    {   /* 006354b7 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x6354bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6354b7u; recomp_jump(c, 0x6354bdu); return;
}
__attribute__((noinline)) void fn_006354bd(X86 *RECOMP_CTX c) {
    {   /* 006354bd CMP byte ptr [EAX + 0x4],0x18 */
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
    if (c->eflags_zf) { c->eip = 0x6354c1u; recomp_jump(c, 0x635352u); return; }  /* 006354c1 JE 0x635352 */
    c->eip = 0x6354c1u; recomp_jump(c, 0x6354c7u); return;
}
__attribute__((noinline)) void fn_006354c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006354c7 MOV EAX,dword ptr [ESI] */
    {   /* 006354c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006354ca MOV ECX,ESI */
    {   /* 006354cc CALL dword ptr [EAX + 0x384] */
        uint32_t t_ = rd32((c->r[0] + 0x384u));
        c->r[4] -= 4; wr32(c->r[4], 0x6354d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6354ccu; recomp_jump(c, 0x6354d2u); return;
}
__attribute__((noinline)) void fn_006354d2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006354d2 MOV EDX,dword ptr [EDI] */
    {   /* 006354d4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006354d5 MOV ECX,EDI */
    {   /* 006354d7 CALL dword ptr [EDX + 0x38c] */
        uint32_t t_ = rd32((c->r[2] + 0x38cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6354ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6354d7u; recomp_jump(c, 0x6354ddu); return;
}
__attribute__((noinline)) void fn_006354dd(X86 *RECOMP_CTX c) {
    c->eip = 0x6354ddu; recomp_jump(c, 0x63551au); return;  /* 006354dd JMP 0x63551a */
}
__attribute__((noinline)) void fn_006354df(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006354df MOV ECX,ESI */
    {   /* 006354e1 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6354e6u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x6354e1u; recomp_jump(c, 0x6354e6u); return;
}
__attribute__((noinline)) void fn_006354e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006354e6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006354e8 MOV ECX,ESI */
    {   /* 006354ea CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x6354f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6354eau; recomp_jump(c, 0x6354f0u); return;
}
__attribute__((noinline)) void fn_006354f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadcc18u);  /* 006354f0 MOV ECX,dword ptr [0xadcc18] */
    c->r[2] = rd32(c->r[6]);  /* 006354f6 MOV EDX,dword ptr [ESI] */
    {   /* 006354f8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006354f9 PUSH 0x631c40 */
        uint32_t v_ = 0x631c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006354fe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006354ff MOV ECX,ESI */
    {   /* 00635501 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x635507u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x635501u; recomp_jump(c, 0x635507u); return;
}
__attribute__((noinline)) void fn_00635507(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 00635507 MOV ECX,dword ptr [0xad76b4] */
    {   /* 0063550d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadcc18u);  /* 0063550e MOV EAX,dword ptr [0xadcc18] */
    {   /* 00635513 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00635514 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00635515 CALL 0x441bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63551au);
        recomp_call(c, 0x441bb0u);
    }
    c->eip = 0x635515u; recomp_jump(c, 0x63551au); return;
}
__attribute__((noinline)) void fn_0063551a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0063551a MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063551c MOV ECX,ESI */
    {   /* 0063551e CALL dword ptr [EDX + 0x380] */
        uint32_t t_ = rd32((c->r[2] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x635524u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63551eu; recomp_jump(c, 0x635524u); return;
}
__attribute__((noinline)) void fn_00635524(X86 *RECOMP_CTX c) {
    {   /* 00635524 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x635526u; recomp_jump(c, 0x635594u); return; }  /* 00635526 JE 0x635594 */
    c->eip = 0x635526u; recomp_jump(c, 0x635528u); return;
}
__attribute__((noinline)) void fn_00635528(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00635528 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063552a MOV ECX,ESI */
    {   /* 0063552c CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x635532u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63552cu; recomp_jump(c, 0x635532u); return;
}
__attribute__((noinline)) void fn_00635532(X86 *RECOMP_CTX c) {
    {   /* 00635532 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x635534u; recomp_jump(c, 0x635594u); return; }  /* 00635534 JE 0x635594 */
    c->eip = 0x635534u; recomp_jump(c, 0x635536u); return;
}
__attribute__((noinline)) void fn_00635536(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00635536 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00635538 MOV ECX,ESI */
    {   /* 0063553a CALL dword ptr [EDX + 0x380] */
        uint32_t t_ = rd32((c->r[2] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x635540u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63553au; recomp_jump(c, 0x635540u); return;
}
__attribute__((noinline)) void fn_00635540(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00635540 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 00635542 MOV ECX,EAX */
    {   /* 00635544 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x63554au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x635544u; recomp_jump(c, 0x63554au); return;
}
__attribute__((noinline)) void fn_0063554a(X86 *RECOMP_CTX c) {
    {   /* 0063554a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63554cu; recomp_jump(c, 0x635594u); return; }  /* 0063554c JE 0x635594 */
    c->eip = 0x63554cu; recomp_jump(c, 0x63554eu); return;
}
bool unit_0063537b(X86* c, uint32_t va) {
    switch (va) {
    case 0x63537b: fn_0063537b(c); return true;
    case 0x635388: fn_00635388(c); return true;
    case 0x63538c: fn_0063538c(c); return true;
    case 0x635393: fn_00635393(c); return true;
    case 0x635395: fn_00635395(c); return true;
    case 0x63539f: fn_0063539f(c); return true;
    case 0x6353ab: fn_006353ab(c); return true;
    case 0x6353b3: fn_006353b3(c); return true;
    case 0x6353bb: fn_006353bb(c); return true;
    case 0x6353c6: fn_006353c6(c); return true;
    case 0x6353d3: fn_006353d3(c); return true;
    case 0x6353db: fn_006353db(c); return true;
    case 0x6353e6: fn_006353e6(c); return true;
    case 0x6353ee: fn_006353ee(c); return true;
    case 0x6353f8: fn_006353f8(c); return true;
    case 0x635401: fn_00635401(c); return true;
    case 0x635409: fn_00635409(c); return true;
    case 0x63540e: fn_0063540e(c); return true;
    case 0x635416: fn_00635416(c); return true;
    case 0x63541d: fn_0063541d(c); return true;
    case 0x635421: fn_00635421(c); return true;
    case 0x635428: fn_00635428(c); return true;
    case 0x635431: fn_00635431(c); return true;
    case 0x635439: fn_00635439(c); return true;
    case 0x635445: fn_00635445(c); return true;
    case 0x63544d: fn_0063544d(c); return true;
    case 0x63545c: fn_0063545c(c); return true;
    case 0x635466: fn_00635466(c); return true;
    case 0x635473: fn_00635473(c); return true;
    case 0x63547b: fn_0063547b(c); return true;
    case 0x635489: fn_00635489(c); return true;
    case 0x63548d: fn_0063548d(c); return true;
    case 0x635497: fn_00635497(c); return true;
    case 0x63549e: fn_0063549e(c); return true;
    case 0x6354a2: fn_006354a2(c); return true;
    case 0x6354ac: fn_006354ac(c); return true;
    case 0x6354b3: fn_006354b3(c); return true;
    case 0x6354bd: fn_006354bd(c); return true;
    case 0x6354c7: fn_006354c7(c); return true;
    case 0x6354d2: fn_006354d2(c); return true;
    case 0x6354dd: fn_006354dd(c); return true;
    case 0x6354df: fn_006354df(c); return true;
    case 0x6354e6: fn_006354e6(c); return true;
    case 0x6354f0: fn_006354f0(c); return true;
    case 0x635507: fn_00635507(c); return true;
    case 0x63551a: fn_0063551a(c); return true;
    case 0x635524: fn_00635524(c); return true;
    case 0x635528: fn_00635528(c); return true;
    case 0x635532: fn_00635532(c); return true;
    case 0x635536: fn_00635536(c); return true;
    case 0x635540: fn_00635540(c); return true;
    case 0x63554a: fn_0063554a(c); return true;
    default: return false;
    }
}
