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
__attribute__((noinline)) void fn_00730000(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 00730000 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 00730003 CMP dword ptr [ECX + 0xc],EAX */
        uint32_t ad_ = (c->r[1] + 0xcu);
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x730006u; recomp_jump(c, 0x730058u); return; }  /* 00730006 JA 0x730058 */
    c->eip = 0x730006u; recomp_jump(c, 0x730008u); return;
}
__attribute__((noinline)) void fn_00730008(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 00730008 MOV EDI,dword ptr [EDI] */
    {   /* 0073000a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73000cu; recomp_jump(c, 0x730000u); return; }  /* 0073000c JNE 0x730000 */
    c->eip = 0x73000cu; recomp_jump(c, 0x73000eu); return;
}
__attribute__((noinline)) void fn_0073000e(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x4u);  /* 0073000e LEA EDI,dword ptr [ESI + 0x4] */
    {   /* 00730011 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 00730012 MOV dword ptr [ESP + 0x14],ESI */
    {   /* 00730016 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x73001cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x730016u; recomp_jump(c, 0x73001cu); return;
}
__attribute__((noinline)) void fn_0073001c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0073001c LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00730020 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x284u);  /* 00730021 LEA ECX,dword ptr [EBP + 0x284] */
    {   /* 00730027 CALL 0x6cd4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73002cu);
        recomp_call(c, 0x6cd4c0u);
    }
    c->eip = 0x730027u; recomp_jump(c, 0x73002cu); return;
}
__attribute__((noinline)) void fn_0073002c(X86 *RECOMP_CTX c) {
    {   /* 0073002c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073002d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x730033u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73002du; recomp_jump(c, 0x730033u); return;
}
__attribute__((noinline)) void fn_00730033(X86 *RECOMP_CTX c) {
    {   /* 00730033 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x730035u; recomp_jump(c, 0x73003fu); return; }  /* 00730035 JNE 0x73003f */
    c->eip = 0x730035u; recomp_jump(c, 0x730037u); return;
}
__attribute__((noinline)) void fn_00730037(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00730037 MOV EDX,dword ptr [ESI] */
    {   /* 00730039 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073003b MOV ECX,ESI */
    {   /* 0073003d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73003fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73003du; recomp_jump(c, 0x73003fu); return;
}
__attribute__((noinline)) void fn_0073003f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0073003f MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00730042 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730043 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x294u);  /* 00730044 LEA ECX,dword ptr [EBP + 0x294] */
    {   /* 0073004a CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x73004fu);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x73004au; recomp_jump(c, 0x73004fu); return;
}
__attribute__((noinline)) void fn_0073004f(X86 *RECOMP_CTX c) {
    {   /* 0073004f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[5]));  /* 00730050 MOV dword ptr [ESI + 0x10],EBP */
    {   /* 00730053 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00730054 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00730055 RET 0x4 */
}
__attribute__((noinline)) void fn_00730058(X86 *RECOMP_CTX c) {
    {   /* 00730058 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0x4u);  /* 00730059 LEA EBX,dword ptr [ESI + 0x4] */
    {   /* 0073005c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0073005d MOV dword ptr [ESP + 0x18],ESI */
    {   /* 00730061 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x730067u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x730061u; recomp_jump(c, 0x730067u); return;
}
__attribute__((noinline)) void fn_00730067(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 00730067 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0073006b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073006c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x284u);  /* 0073006d LEA ECX,dword ptr [EBP + 0x284] */
    {   /* 00730073 CALL 0x506fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x730078u);
        recomp_call(c, 0x506fe0u);
    }
    c->eip = 0x730073u; recomp_jump(c, 0x730078u); return;
}
__attribute__((noinline)) void fn_00730078(X86 *RECOMP_CTX c) {
    {   /* 00730078 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730079 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73007fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x730079u; recomp_jump(c, 0x73007fu); return;
}
__attribute__((noinline)) void fn_0073007f(X86 *RECOMP_CTX c) {
    {   /* 0073007f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x73007fu; recomp_jump(c, 0x730080u); return;
}
__attribute__((noinline)) void fn_00730080(X86 *RECOMP_CTX c) {
    {   /* 00730080 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x730082u; recomp_jump(c, 0x73003fu); return; }  /* 00730082 JNE 0x73003f */
    c->eip = 0x730082u; recomp_jump(c, 0x730084u); return;
}
__attribute__((noinline)) void fn_00730084(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00730084 MOV EAX,dword ptr [ESI] */
    {   /* 00730086 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00730088 MOV ECX,ESI */
    {   /* 0073008a CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73008cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73008au; recomp_jump(c, 0x73008cu); return;
}
__attribute__((noinline)) void fn_0073008c(X86 *RECOMP_CTX c) {
    c->eip = 0x73008cu; recomp_jump(c, 0x73003fu); return;  /* 0073008c JMP 0x73003f */
}
__attribute__((noinline)) void fn_00730090(X86 *RECOMP_CTX c) {
    {   /* 00730090 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730091 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 00730092 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 00730096 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730097 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00730098 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0073009c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073009d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0073009e MOV EBX,ECX */
    {   /* 007300a0 CALL 0x7718f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7300a5u);
        recomp_call(c, 0x7718f0u);
    }
    c->eip = 0x7300a0u; recomp_jump(c, 0x7300a5u); return;
}
__attribute__((noinline)) void fn_007300a5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x280u))) & 0xffu);  /* 007300a5 MOV AL,byte ptr [EBX + 0x280] */
    wr8((c->r[7] + 0x280u), (uint8_t)((uint8_t)c->r[0]));  /* 007300ab MOV byte ptr [EDI + 0x280],AL */
    c->r[6] = rd32((c->r[3] + 0x288u));  /* 007300b1 MOV ESI,dword ptr [EBX + 0x288] */
    {   /* 007300b7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7300b9u; recomp_jump(c, 0x730118u); return; }  /* 007300b9 JE 0x730118 */
    c->eip = 0x7300b9u; recomp_jump(c, 0x7300bbu); return;
}
__attribute__((noinline)) void fn_007300bb(X86 *RECOMP_CTX c) {
    c->eip = 0x7300bbu; recomp_jump(c, 0x7300c0u); return;  /* 007300bb JMP 0x7300c0 */
}
__attribute__((noinline)) void fn_007300c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007300c0 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 007300c3 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[6] + 0x8u);  /* 007300c5 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 007300c8 MOV ESI,dword ptr [ESI] */
    {   /* 007300ca PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007300cb CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x7300ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7300cbu; recomp_jump(c, 0x7300ceu); return;
}
__attribute__((noinline)) void fn_007300ce(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 007300ce MOV EDI,EAX */
    {   /* 007300d0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 007300d2 MOV dword ptr [ESP + 0x18],EDI */
    if (c->eflags_zf) { c->eip = 0x7300d6u; recomp_jump(c, 0x7300e2u); return; }  /* 007300d6 JE 0x7300e2 */
    c->eip = 0x7300d6u; recomp_jump(c, 0x7300d8u); return;
}
__attribute__((noinline)) void fn_007300d8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 007300d8 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 007300db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007300dc CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7300e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7300dcu; recomp_jump(c, 0x7300e2u); return;
}
__attribute__((noinline)) void fn_007300e2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 007300e2 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 007300e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007300e7 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 007300eb ADD ECX,0x284 */
        uint32_t a_ = c->r[1], b_ = 0x284u;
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
    {   /* 007300f1 CALL 0x6cd4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7300f6u);
        recomp_call(c, 0x6cd4c0u);
    }
    c->eip = 0x7300f1u; recomp_jump(c, 0x7300f6u); return;
}
__attribute__((noinline)) void fn_007300f6(X86 *RECOMP_CTX c) {
    {   /* 007300f6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7300f8u; recomp_jump(c, 0x730110u); return; }  /* 007300f8 JE 0x730110 */
    c->eip = 0x7300f8u; recomp_jump(c, 0x7300fau); return;
}
__attribute__((noinline)) void fn_007300fa(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 007300fa LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 007300fd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007300fe CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x730104u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7300feu; recomp_jump(c, 0x730104u); return;
}
__attribute__((noinline)) void fn_00730104(X86 *RECOMP_CTX c) {
    {   /* 00730104 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x730106u; recomp_jump(c, 0x730110u); return; }  /* 00730106 JNE 0x730110 */
    c->eip = 0x730106u; recomp_jump(c, 0x730108u); return;
}
__attribute__((noinline)) void fn_00730108(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00730108 MOV EAX,dword ptr [EDI] */
    {   /* 0073010a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073010c MOV ECX,EDI */
    {   /* 0073010e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x730110u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73010eu; recomp_jump(c, 0x730110u); return;
}
__attribute__((noinline)) void fn_00730110(X86 *RECOMP_CTX c) {
    {   /* 00730110 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x730112u; recomp_jump(c, 0x7300c0u); return; }  /* 00730112 JNE 0x7300c0 */
    c->eip = 0x730112u; recomp_jump(c, 0x730114u); return;
}
__attribute__((noinline)) void fn_00730114(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00730114 MOV EDI,dword ptr [ESP + 0x14] */
    c->eip = 0x730114u; recomp_jump(c, 0x730118u); return;
}
__attribute__((noinline)) void fn_00730118(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x2a8u));  /* 00730118 MOV ECX,dword ptr [EBX + 0x2a8] */
    wr32((c->r[7] + 0x2a8u), (uint32_t)(c->r[1]));  /* 0073011e MOV dword ptr [EDI + 0x2a8],ECX */
    c->r[1] = rd32((c->r[3] + 0x208u));  /* 00730124 MOV ECX,dword ptr [EBX + 0x208] */
    c->r[2] = rd32(c->r[1]);  /* 0073012a MOV EDX,dword ptr [ECX] */
    {   /* 0073012c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073012d CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x730130u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73012du; recomp_jump(c, 0x730130u); return;
}
__attribute__((noinline)) void fn_00730130(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00730130 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[6] = rd32((c->r[3] + 0x208u));  /* 00730134 MOV ESI,dword ptr [EBX + 0x208] */
    c->r[7] = c->r[0];  /* 0073013a MOV EDI,EAX */
    {   /* 0073013c CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x73013eu; recomp_jump(c, 0x730172u); return; }  /* 0073013e JE 0x730172 */
    c->eip = 0x73013eu; recomp_jump(c, 0x730140u); return;
}
__attribute__((noinline)) void fn_00730140(X86 *RECOMP_CTX c) {
    {   /* 00730140 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x730142u; recomp_jump(c, 0x73015eu); return; }  /* 00730142 JE 0x73015e */
    c->eip = 0x730142u; recomp_jump(c, 0x730144u); return;
}
__attribute__((noinline)) void fn_00730144(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00730144 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00730147 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730148 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73014eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x730148u; recomp_jump(c, 0x73014eu); return;
}
__attribute__((noinline)) void fn_0073014e(X86 *RECOMP_CTX c) {
    {   /* 0073014e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x730150u; recomp_jump(c, 0x73015eu); return; }  /* 00730150 JNE 0x73015e */
    c->eip = 0x730150u; recomp_jump(c, 0x730152u); return;
}
__attribute__((noinline)) void fn_00730152(X86 *RECOMP_CTX c) {
    {   /* 00730152 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x730154u; recomp_jump(c, 0x73015eu); return; }  /* 00730154 JE 0x73015e */
    c->eip = 0x730154u; recomp_jump(c, 0x730156u); return;
}
__attribute__((noinline)) void fn_00730156(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00730156 MOV EDX,dword ptr [ESI] */
    {   /* 00730158 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073015a MOV ECX,ESI */
    {   /* 0073015c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73015eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73015cu; recomp_jump(c, 0x73015eu); return;
}
__attribute__((noinline)) void fn_0073015e(X86 *RECOMP_CTX c) {
    {   /* 0073015e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x208u), (uint32_t)(c->r[7]));  /* 00730160 MOV dword ptr [EBX + 0x208],EDI */
    if (c->eflags_zf) { c->eip = 0x730166u; recomp_jump(c, 0x730172u); return; }  /* 00730166 JE 0x730172 */
    c->eip = 0x730166u; recomp_jump(c, 0x730168u); return;
}
__attribute__((noinline)) void fn_00730168(X86 *RECOMP_CTX c) {
    {   /* 00730168 ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 0073016b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073016c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x730172u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73016cu; recomp_jump(c, 0x730172u); return;
}
__attribute__((noinline)) void fn_00730172(X86 *RECOMP_CTX c) {
    {   /* 00730172 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00730173 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00730174 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00730175 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00730176 RET 0x8 */
}
__attribute__((noinline)) void fn_00730180(X86 *RECOMP_CTX c) {
    {   /* 00730180 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730181 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730182 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00730183 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00730187 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00730188 MOV ESI,ECX */
    {   /* 0073018a CALL 0x72c350 */
        c->r[4] -= 4; wr32(c->r[4], 0x73018fu);
        recomp_call(c, 0x72c350u);
    }
    c->eip = 0x73018au; recomp_jump(c, 0x73018fu); return;
}
__attribute__((noinline)) void fn_0073018f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 0073018f MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00730195 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 00730197 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0073019b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073019c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0073019e LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 007301a2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007301a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 007301a4 MOV dword ptr [ESP + 0x1c],0x1 */
    {   /* 007301ac CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7301afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7301acu; recomp_jump(c, 0x7301afu); return;
}
__attribute__((noinline)) void fn_007301af(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 007301af MOV AL,byte ptr [ESP + 0x24] */
    {   /* 007301b3 ADD ESP,0x14 */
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
    {   /* 007301b6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007301b8 SETNE AL */
    c->r[1] = c->r[7];  /* 007301bb MOV ECX,EDI */
    wr8((c->r[6] + 0x280u), (uint8_t)((uint8_t)c->r[0]));  /* 007301bd MOV byte ptr [ESI + 0x280],AL */
    {   /* 007301c3 CALL 0x70e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7301c8u);
        recomp_call(c, 0x70e4f0u);
    }
    c->eip = 0x7301c3u; recomp_jump(c, 0x7301c8u); return;
}
__attribute__((noinline)) void fn_007301c8(X86 *RECOMP_CTX c) {
    {   /* 007301c8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007301c9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007301ca POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007301cb RET 0x4 */
}
__attribute__((noinline)) void fn_007301d0(X86 *RECOMP_CTX c) {
    {   /* 007301d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007301d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007301d2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007301d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007301d7 MOV ESI,ECX */
    {   /* 007301d9 CALL 0x72c360 */
        c->r[4] -= 4; wr32(c->r[4], 0x7301deu);
        recomp_call(c, 0x72c360u);
    }
    c->eip = 0x7301d9u; recomp_jump(c, 0x7301deu); return;
}
__attribute__((noinline)) void fn_007301de(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 007301de MOV ECX,EDI */
    {   /* 007301e0 CALL 0x70d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7301e5u);
        recomp_call(c, 0x70d9a0u);
    }
    c->eip = 0x7301e0u; recomp_jump(c, 0x7301e5u); return;
}
__attribute__((noinline)) void fn_007301e5(X86 *RECOMP_CTX c) {
    {   /* 007301e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7301e7u; recomp_jump(c, 0x730203u); return; }  /* 007301e7 JBE 0x730203 */
    c->eip = 0x7301e7u; recomp_jump(c, 0x7301e9u); return;
}
__attribute__((noinline)) void fn_007301e9(X86 *RECOMP_CTX c) {
    {   /* 007301e9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 007301ea MOV EBX,EAX */
    c->r[4] = c->r[4];  /* 007301ec LEA ESP,dword ptr [ESP] */
    c->eip = 0x7301ecu; recomp_jump(c, 0x7301f0u); return;
}
__attribute__((noinline)) void fn_007301f0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 007301f0 MOV ECX,EDI */
    {   /* 007301f2 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x7301f7u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x7301f2u; recomp_jump(c, 0x7301f7u); return;
}
__attribute__((noinline)) void fn_007301f7(X86 *RECOMP_CTX c) {
    {   /* 007301f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007301f8 MOV ECX,ESI */
    {   /* 007301fa CALL 0x72ffb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7301ffu);
        recomp_call(c, 0x72ffb0u);
    }
    c->eip = 0x7301fau; recomp_jump(c, 0x7301ffu); return;
}
__attribute__((noinline)) void fn_007301ff(X86 *RECOMP_CTX c) {
    {   /* 007301ff DEC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x730200u; recomp_jump(c, 0x7301f0u); return; }  /* 00730200 JNE 0x7301f0 */
    c->eip = 0x730200u; recomp_jump(c, 0x730202u); return;
}
__attribute__((noinline)) void fn_00730202(X86 *RECOMP_CTX c) {
    {   /* 00730202 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x730202u; recomp_jump(c, 0x730203u); return;
}
__attribute__((noinline)) void fn_00730203(X86 *RECOMP_CTX c) {
    {   /* 00730203 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00730204 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00730205 RET 0x4 */
}
__attribute__((noinline)) void fn_00730210(X86 *RECOMP_CTX c) {
    {   /* 00730210 SUB ESP,0x8 */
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
    {   /* 00730213 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730214 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00730215 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 00730219 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073021a MOV ESI,ECX */
    {   /* 0073021c CALL 0x72c380 */
        c->r[4] -= 4; wr32(c->r[4], 0x730221u);
        recomp_call(c, 0x72c380u);
    }
    c->eip = 0x73021cu; recomp_jump(c, 0x730221u); return;
}
__attribute__((noinline)) void fn_00730221(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x280u))) & 0xffu);  /* 00730221 MOV AL,byte ptr [ESI + 0x280] */
    {   /* 00730227 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 00730229 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0073022d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073022e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 00730230 LEA EDX,dword ptr [ESP + 0x20] */
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[0]));  /* 00730234 MOV byte ptr [ESP + 0x20],AL */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 00730238 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 0073023e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073023f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 00730240 MOV dword ptr [ESP + 0x1c],0x1 */
    {   /* 00730248 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x73024bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x730248u; recomp_jump(c, 0x73024bu); return;
}
__attribute__((noinline)) void fn_0073024b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x290u));  /* 0073024b MOV EAX,dword ptr [ESI + 0x290] */
    {   /* 00730251 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 00730253 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00730257 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730258 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 0073025a LEA EDX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0073025e MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 00730262 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 00730268 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730269 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x4u));  /* 0073026a MOV dword ptr [ESP + 0x30],0x4 */
    {   /* 00730272 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x730275u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x730272u; recomp_jump(c, 0x730275u); return;
}
__attribute__((noinline)) void fn_00730275(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x288u));  /* 00730275 MOV ESI,dword ptr [ESI + 0x288] */
    {   /* 0073027b ADD ESP,0x28 */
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
    {   /* 0073027e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x730280u; recomp_jump(c, 0x730295u); return; }  /* 00730280 JE 0x730295 */
    c->eip = 0x730280u; recomp_jump(c, 0x730282u); return;
}
__attribute__((noinline)) void fn_00730282(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00730282 MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[6] + 0x8u);  /* 00730284 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 00730287 MOV EAX,dword ptr [EAX] */
    c->r[6] = rd32(c->r[6]);  /* 00730289 MOV ESI,dword ptr [ESI] */
    {   /* 0073028b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073028c MOV ECX,EDI */
    {   /* 0073028e CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x730291u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73028eu; recomp_jump(c, 0x730291u); return;
}
__attribute__((noinline)) void fn_00730291(X86 *RECOMP_CTX c) {
    {   /* 00730291 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x730293u; recomp_jump(c, 0x730282u); return; }  /* 00730293 JNE 0x730282 */
    c->eip = 0x730293u; recomp_jump(c, 0x730295u); return;
}
__attribute__((noinline)) void fn_00730295(X86 *RECOMP_CTX c) {
    {   /* 00730295 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00730296 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00730297 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073029a RET 0x4 */
}
__attribute__((noinline)) void fn_007302a0(X86 *RECOMP_CTX c) {
    {   /* 007302a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007302a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 007302a2 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 007302a6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007302a7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007302a8 MOV EDI,ECX */
    {   /* 007302aa CALL 0x771af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7302afu);
        recomp_call(c, 0x771af0u);
    }
    c->eip = 0x7302aau; recomp_jump(c, 0x7302afu); return;
}
__attribute__((noinline)) void fn_007302af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb48e98u);  /* 007302af MOV EAX,dword ptr [0xb48e98] */
    {   /* 007302b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007302b5 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x7302bau);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x7302b5u; recomp_jump(c, 0x7302bau); return;
}
__attribute__((noinline)) void fn_007302ba(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007302ba MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007302be MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007302c2 ADD ESP,0x4 */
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
    {   /* 007302c5 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007302c7 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x7302cbu; recomp_jump(c, 0x7302dbu); return; }  /* 007302cb JB 0x7302db */
    c->eip = 0x7302cbu; recomp_jump(c, 0x7302cdu); return;
}
__attribute__((noinline)) void fn_007302cd(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007302cd MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007302d1 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007302d3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007302d4 MOV ECX,ESI */
    {   /* 007302d6 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7302dbu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7302d6u; recomp_jump(c, 0x7302dbu); return;
}
__attribute__((noinline)) void fn_007302db(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007302db LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007302df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007302e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007302e1 MOV ECX,ESI */
    {   /* 007302e3 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7302e8u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7302e3u; recomp_jump(c, 0x7302e8u); return;
}
__attribute__((noinline)) void fn_007302e8(X86 *RECOMP_CTX c) {
    {   /* 007302e8 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x280u))) & 0xffu);  /* 007302ea MOV CL,byte ptr [EDI + 0x280] */
    {   /* 007302f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007302f1 PUSH 0x9f8eec */
        uint32_t v_ = 0x9f8eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007302f6 CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7302fbu);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x7302f6u; recomp_jump(c, 0x7302fbu); return;
}
__attribute__((noinline)) void fn_007302fb(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007302fb MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007302ff MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00730303 ADD ESP,0x8 */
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
    {   /* 00730306 CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00730308 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x73030cu; recomp_jump(c, 0x73031cu); return; }  /* 0073030c JB 0x73031c */
    c->eip = 0x73030cu; recomp_jump(c, 0x73030eu); return;
}
__attribute__((noinline)) void fn_0073030e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0073030e MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00730312 ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 00730314 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00730315 MOV ECX,ESI */
    {   /* 00730317 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73031cu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x730317u; recomp_jump(c, 0x73031cu); return;
}
__attribute__((noinline)) void fn_0073031c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0073031c LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00730320 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730321 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00730322 MOV ECX,ESI */
    {   /* 00730324 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x730329u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x730324u; recomp_jump(c, 0x730329u); return;
}
__attribute__((noinline)) void fn_00730329(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x290u));  /* 00730329 MOV EAX,dword ptr [EDI + 0x290] */
    {   /* 0073032f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730330 PUSH 0xa3e5b0 */
        uint32_t v_ = 0xa3e5b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730335 CALL 0x70c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x73033au);
        recomp_call(c, 0x70c260u);
    }
    c->eip = 0x730335u; recomp_jump(c, 0x73033au); return;
}
__attribute__((noinline)) void fn_0073033a(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0073033a MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0073033e MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00730342 ADD ESP,0x8 */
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
    {   /* 00730345 CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00730347 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x73034bu; recomp_jump(c, 0x73035bu); return; }  /* 0073034b JB 0x73035b */
    c->eip = 0x73034bu; recomp_jump(c, 0x73034du); return;
}
__attribute__((noinline)) void fn_0073034d(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0073034d MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00730351 ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 00730353 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00730354 MOV ECX,ESI */
    {   /* 00730356 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73035bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x730356u; recomp_jump(c, 0x73035bu); return;
}
__attribute__((noinline)) void fn_0073035b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0073035b LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0073035f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730360 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00730361 MOV ECX,ESI */
    {   /* 00730363 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x730368u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x730363u; recomp_jump(c, 0x730368u); return;
}
__attribute__((noinline)) void fn_00730368(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x208u));  /* 00730368 MOV EDX,dword ptr [EDI + 0x208] */
    {   /* 0073036e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + 0x48u))) & 0xffffu);  /* 00730370 MOV AX,word ptr [EDX + 0x48] */
    {   /* 00730374 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730375 PUSH 0xa3e5a0 */
        uint32_t v_ = 0xa3e5a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073037a CALL 0x70c1e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73037fu);
        recomp_call(c, 0x70c1e0u);
    }
    c->eip = 0x73037au; recomp_jump(c, 0x73037fu); return;
}
__attribute__((noinline)) void fn_0073037f(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0073037f MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00730383 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00730387 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 0073038b ADD ESP,0x8 */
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
    {   /* 0073038e CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x730390u; recomp_jump(c, 0x7303a0u); return; }  /* 00730390 JB 0x7303a0 */
    c->eip = 0x730390u; recomp_jump(c, 0x730392u); return;
}
__attribute__((noinline)) void fn_00730392(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00730392 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00730396 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 00730398 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00730399 MOV ECX,ESI */
    {   /* 0073039b CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7303a0u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x73039bu; recomp_jump(c, 0x7303a0u); return;
}
__attribute__((noinline)) void fn_007303a0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 007303a0 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 007303a4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007303a5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007303a6 MOV ECX,ESI */
    {   /* 007303a8 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7303adu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7303a8u; recomp_jump(c, 0x7303adu); return;
}
__attribute__((noinline)) void fn_007303ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x208u));  /* 007303ad MOV EAX,dword ptr [EDI + 0x208] */
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 007303b3 MOVZX EAX,word ptr [EAX + 0x8] */
    {   /* 007303b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007303b8 PUSH 0xa3e590 */
        uint32_t v_ = 0xa3e590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007303bd CALL 0x70c1e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7303c2u);
        recomp_call(c, 0x70c1e0u);
    }
    c->eip = 0x7303bdu; recomp_jump(c, 0x7303c2u); return;
}
__attribute__((noinline)) void fn_007303c2(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007303c2 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007303c6 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007303ca ADD ESP,0x8 */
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
    {   /* 007303cd CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007303cf MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x7303d3u; recomp_jump(c, 0x7303e3u); return; }  /* 007303d3 JB 0x7303e3 */
    c->eip = 0x7303d3u; recomp_jump(c, 0x7303d5u); return;
}
__attribute__((noinline)) void fn_007303d5(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007303d5 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007303d9 ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007303db PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007303dc MOV ECX,ESI */
    {   /* 007303de CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7303e3u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7303deu; recomp_jump(c, 0x7303e3u); return;
}
__attribute__((noinline)) void fn_007303e3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007303e3 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007303e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007303e8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007303e9 MOV ECX,ESI */
    {   /* 007303eb CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7303f0u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7303ebu; recomp_jump(c, 0x7303f0u); return;
}
__attribute__((noinline)) void fn_007303f0(X86 *RECOMP_CTX c) {
    {   /* 007303f0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007303f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007303f2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007303f3 RET 0x4 */
}
__attribute__((noinline)) void fn_00730400(X86 *RECOMP_CTX c) {
    {   /* 00730400 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00730401 MOV ESI,ECX */
    {   /* 00730403 CALL 0x72fdc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x730408u);
        recomp_call(c, 0x72fdc0u);
    }
    c->eip = 0x730403u; recomp_jump(c, 0x730408u); return;
}
__attribute__((noinline)) void fn_00730408(X86 *RECOMP_CTX c) {
    {   /* 00730408 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73040du; recomp_jump(c, 0x730418u); return; }  /* 0073040d JE 0x730418 */
    c->eip = 0x73040du; recomp_jump(c, 0x73040fu); return;
}
__attribute__((noinline)) void fn_0073040f(X86 *RECOMP_CTX c) {
    {   /* 0073040f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730410 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x730415u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x730410u; recomp_jump(c, 0x730415u); return;
}
__attribute__((noinline)) void fn_00730415(X86 *RECOMP_CTX c) {
    {   /* 00730415 ADD ESP,0x4 */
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
    c->eip = 0x730415u; recomp_jump(c, 0x730418u); return;
}
__attribute__((noinline)) void fn_00730418(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00730418 MOV EAX,ESI */
    {   /* 0073041a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073041b RET 0x4 */
}
__attribute__((noinline)) void fn_00730420(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48e98u;  /* 00730420 MOV EAX,0xb48e98 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00730425 RET */
}
__attribute__((noinline)) void fn_00730430(X86 *RECOMP_CTX c) {
    {   /* 00730430 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00730431 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x294u);  /* 00730433 LEA ECX,dword ptr [ESI + 0x294] */
    {   /* 00730439 CALL 0x72fdc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73043eu);
        recomp_call(c, 0x72fdc0u);
    }
    c->eip = 0x730439u; recomp_jump(c, 0x73043eu); return;
}
__attribute__((noinline)) void fn_0073043e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x284u);  /* 0073043e LEA ECX,dword ptr [ESI + 0x284] */
    {   /* 00730444 CALL 0x72fec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x730449u);
        recomp_call(c, 0x72fec0u);
    }
    c->eip = 0x730444u; recomp_jump(c, 0x730449u); return;
}
__attribute__((noinline)) void fn_00730449(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00730449 MOV ECX,ESI */
    {   /* 0073044b CALL 0x741680 */
        c->r[4] -= 4; wr32(c->r[4], 0x730450u);
        recomp_call(c, 0x741680u);
    }
    c->eip = 0x73044bu; recomp_jump(c, 0x730450u); return;
}
__attribute__((noinline)) void fn_00730450(X86 *RECOMP_CTX c) {
    {   /* 00730450 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x730455u; recomp_jump(c, 0x730460u); return; }  /* 00730455 JE 0x730460 */
    c->eip = 0x730455u; recomp_jump(c, 0x730457u); return;
}
__attribute__((noinline)) void fn_00730457(X86 *RECOMP_CTX c) {
    {   /* 00730457 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730458 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73045du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x730458u; recomp_jump(c, 0x73045du); return;
}
__attribute__((noinline)) void fn_0073045d(X86 *RECOMP_CTX c) {
    {   /* 0073045d ADD ESP,0x4 */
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
    c->eip = 0x73045du; recomp_jump(c, 0x730460u); return;
}
__attribute__((noinline)) void fn_00730460(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00730460 MOV EAX,ESI */
    {   /* 00730462 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00730463 RET 0x4 */
}
__attribute__((noinline)) void fn_00730470(X86 *RECOMP_CTX c) {
    {   /* 00730470 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730471 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730472 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00730473 MOV ESI,ECX */
    {   /* 00730475 CALL 0x7718d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73047au);
        recomp_call(c, 0x7718d0u);
    }
    c->eip = 0x730475u; recomp_jump(c, 0x73047au); return;
}
__attribute__((noinline)) void fn_0073047a(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3e5b8u));  /* 0073047a MOV dword ptr [ESI],0xa3e5b8 */
    wr8((c->r[6] + 0x280u), (uint8_t)(0x1u));  /* 00730480 MOV byte ptr [ESI + 0x280],0x1 */
    {   /* 00730487 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x290u), (uint32_t)(c->r[3]));  /* 00730489 MOV dword ptr [ESI + 0x290],EBX */
    wr32((c->r[6] + 0x288u), (uint32_t)(c->r[3]));  /* 0073048f MOV dword ptr [ESI + 0x288],EBX */
    wr32((c->r[6] + 0x28cu), (uint32_t)(c->r[3]));  /* 00730495 MOV dword ptr [ESI + 0x28c],EBX */
    wr32((c->r[6] + 0x284u), (uint32_t)(0xa3e54cu));  /* 0073049b MOV dword ptr [ESI + 0x284],0xa3e54c */
    {   /* 007304a5 PUSH 0x94 */
        uint32_t v_ = 0x94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x294u), (uint32_t)(0xa3e530u));  /* 007304aa MOV dword ptr [ESI + 0x294],0xa3e530 */
    wr32((c->r[6] + 0x298u), (uint32_t)(0x25u));  /* 007304b4 MOV dword ptr [ESI + 0x298],0x25 */
    wr32((c->r[6] + 0x2a0u), (uint32_t)(c->r[3]));  /* 007304be MOV dword ptr [ESI + 0x2a0],EBX */
    {   /* 007304c4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7304c9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7304c4u; recomp_jump(c, 0x7304c9u); return;
}
__attribute__((noinline)) void fn_007304c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x298u));  /* 007304c9 MOV ECX,dword ptr [ESI + 0x298] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 007304cf SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 007304d2 MOV EDX,ECX */
    c->r[7] = c->r[0];  /* 007304d4 MOV EDI,EAX */
    wr32((c->r[6] + 0x29cu), (uint32_t)(c->r[7]));  /* 007304d6 MOV dword ptr [ESI + 0x29c],EDI */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 007304dc SHR ECX,0x2 */
    {   /* 007304df XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 007304e1 STOSD.REP */
    c->r[1] = c->r[2];  /* 007304e3 MOV ECX,EDX */
    {   /* 007304e5 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 007304e8 STOSB.REP */
    wr8((c->r[6] + 0x2a4u), (uint8_t)(0x1u));  /* 007304ea MOV byte ptr [ESI + 0x2a4],0x1 */
    wr32((c->r[6] + 0x294u), (uint32_t)(0xa3e574u));  /* 007304f1 MOV dword ptr [ESI + 0x294],0xa3e574 */
    {   /* 007304fb ADD ESP,0x4 */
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
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 007304fe FLD float ptr [0xa3a9dc] */
    {   /* 00730504 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    fset(c, 0, -(ST(c, 0)));  /* 00730505 FCHS */
    wr8((c->r[6] + 0x2acu), (uint8_t)((uint8_t)c->r[3]));  /* 00730507 MOV byte ptr [ESI + 0x2ac],BL */
    {   /* 0073050d FSTP float ptr [ESI + 0x2a8] */
        wrf32((c->r[6] + 0x2a8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = c->r[6];  /* 00730513 MOV EAX,ESI */
    {   /* 00730515 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00730516 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00730517 RET */
}
__attribute__((noinline)) void fn_00730520(X86 *RECOMP_CTX c) {
    {   /* 00730520 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730521 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730522 PUSH 0x300 */
        uint32_t v_ = 0x300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00730527 MOV EDI,ECX */
    {   /* 00730529 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73052eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x730529u; recomp_jump(c, 0x73052eu); return;
}
__attribute__((noinline)) void fn_0073052e(X86 *RECOMP_CTX c) {
    {   /* 0073052e ADD ESP,0x4 */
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
    {   /* 00730531 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x730533u; recomp_jump(c, 0x730552u); return; }  /* 00730533 JE 0x730552 */
    c->eip = 0x730533u; recomp_jump(c, 0x730535u); return;
}
__attribute__((noinline)) void fn_00730535(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00730535 MOV ECX,EAX */
    {   /* 00730537 CALL 0x730470 */
        c->r[4] -= 4; wr32(c->r[4], 0x73053cu);
        recomp_call(c, 0x730470u);
    }
    c->eip = 0x730537u; recomp_jump(c, 0x73053cu); return;
}
__attribute__((noinline)) void fn_0073053c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073053c MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0073053e MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00730542 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730543 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00730544 MOV ECX,EDI */
    {   /* 00730546 CALL 0x730090 */
        c->r[4] -= 4; wr32(c->r[4], 0x73054bu);
        recomp_call(c, 0x730090u);
    }
    c->eip = 0x730546u; recomp_jump(c, 0x73054bu); return;
}
__attribute__((noinline)) void fn_0073054b(X86 *RECOMP_CTX c) {
    {   /* 0073054b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0073054c MOV EAX,ESI */
    {   /* 0073054e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073054f RET 0x4 */
}
__attribute__((noinline)) void fn_00730552(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00730552 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00730556 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730557 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00730559 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073055a MOV ECX,EDI */
    {   /* 0073055c CALL 0x730090 */
        c->r[4] -= 4; wr32(c->r[4], 0x730561u);
        recomp_call(c, 0x730090u);
    }
    c->eip = 0x73055cu; recomp_jump(c, 0x730561u); return;
}
__attribute__((noinline)) void fn_00730561(X86 *RECOMP_CTX c) {
    {   /* 00730561 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00730562 MOV EAX,ESI */
    {   /* 00730564 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00730565 RET 0x4 */
}
__attribute__((noinline)) void fn_00730570(X86 *RECOMP_CTX c) {
    {   /* 00730570 PUSH 0x300 */
        uint32_t v_ = 0x300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00730575 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73057au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x730575u; recomp_jump(c, 0x73057au); return;
}
__attribute__((noinline)) void fn_0073057a(X86 *RECOMP_CTX c) {
    {   /* 0073057a ADD ESP,0x4 */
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
    {   /* 0073057d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73057fu; recomp_jump(c, 0x730588u); return; }  /* 0073057f JE 0x730588 */
    c->eip = 0x73057fu; recomp_jump(c, 0x730581u); return;
}
__attribute__((noinline)) void fn_00730581(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00730581 MOV ECX,EAX */
    c->eip = 0x730583u; recomp_jump(c, 0x730470u); return;  /* 00730583 JMP 0x730470 */
}
__attribute__((noinline)) void fn_00730588(X86 *RECOMP_CTX c) {
    {   /* 00730588 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073058a RET */
}
bool unit_00730000(X86* c, uint32_t va) {
    switch (va) {
    case 0x730000: fn_00730000(c); return true;
    case 0x730008: fn_00730008(c); return true;
    case 0x73000e: fn_0073000e(c); return true;
    case 0x73001c: fn_0073001c(c); return true;
    case 0x73002c: fn_0073002c(c); return true;
    case 0x730033: fn_00730033(c); return true;
    case 0x730037: fn_00730037(c); return true;
    case 0x73003f: fn_0073003f(c); return true;
    case 0x73004f: fn_0073004f(c); return true;
    case 0x730058: fn_00730058(c); return true;
    case 0x730067: fn_00730067(c); return true;
    case 0x730078: fn_00730078(c); return true;
    case 0x73007f: fn_0073007f(c); return true;
    case 0x730080: fn_00730080(c); return true;
    case 0x730084: fn_00730084(c); return true;
    case 0x73008c: fn_0073008c(c); return true;
    case 0x730090: fn_00730090(c); return true;
    case 0x7300a5: fn_007300a5(c); return true;
    case 0x7300bb: fn_007300bb(c); return true;
    case 0x7300c0: fn_007300c0(c); return true;
    case 0x7300ce: fn_007300ce(c); return true;
    case 0x7300d8: fn_007300d8(c); return true;
    case 0x7300e2: fn_007300e2(c); return true;
    case 0x7300f6: fn_007300f6(c); return true;
    case 0x7300fa: fn_007300fa(c); return true;
    case 0x730104: fn_00730104(c); return true;
    case 0x730108: fn_00730108(c); return true;
    case 0x730110: fn_00730110(c); return true;
    case 0x730114: fn_00730114(c); return true;
    case 0x730118: fn_00730118(c); return true;
    case 0x730130: fn_00730130(c); return true;
    case 0x730140: fn_00730140(c); return true;
    case 0x730144: fn_00730144(c); return true;
    case 0x73014e: fn_0073014e(c); return true;
    case 0x730152: fn_00730152(c); return true;
    case 0x730156: fn_00730156(c); return true;
    case 0x73015e: fn_0073015e(c); return true;
    case 0x730168: fn_00730168(c); return true;
    case 0x730172: fn_00730172(c); return true;
    case 0x730180: fn_00730180(c); return true;
    case 0x73018f: fn_0073018f(c); return true;
    case 0x7301af: fn_007301af(c); return true;
    case 0x7301c8: fn_007301c8(c); return true;
    case 0x7301d0: fn_007301d0(c); return true;
    case 0x7301de: fn_007301de(c); return true;
    case 0x7301e5: fn_007301e5(c); return true;
    case 0x7301e9: fn_007301e9(c); return true;
    case 0x7301f0: fn_007301f0(c); return true;
    case 0x7301f7: fn_007301f7(c); return true;
    case 0x7301ff: fn_007301ff(c); return true;
    case 0x730202: fn_00730202(c); return true;
    case 0x730203: fn_00730203(c); return true;
    case 0x730210: fn_00730210(c); return true;
    case 0x730221: fn_00730221(c); return true;
    case 0x73024b: fn_0073024b(c); return true;
    case 0x730275: fn_00730275(c); return true;
    case 0x730282: fn_00730282(c); return true;
    case 0x730291: fn_00730291(c); return true;
    case 0x730295: fn_00730295(c); return true;
    case 0x7302a0: fn_007302a0(c); return true;
    case 0x7302af: fn_007302af(c); return true;
    case 0x7302ba: fn_007302ba(c); return true;
    case 0x7302cd: fn_007302cd(c); return true;
    case 0x7302db: fn_007302db(c); return true;
    case 0x7302e8: fn_007302e8(c); return true;
    case 0x7302fb: fn_007302fb(c); return true;
    case 0x73030e: fn_0073030e(c); return true;
    case 0x73031c: fn_0073031c(c); return true;
    case 0x730329: fn_00730329(c); return true;
    case 0x73033a: fn_0073033a(c); return true;
    case 0x73034d: fn_0073034d(c); return true;
    case 0x73035b: fn_0073035b(c); return true;
    case 0x730368: fn_00730368(c); return true;
    case 0x73037f: fn_0073037f(c); return true;
    case 0x730392: fn_00730392(c); return true;
    case 0x7303a0: fn_007303a0(c); return true;
    case 0x7303ad: fn_007303ad(c); return true;
    case 0x7303c2: fn_007303c2(c); return true;
    case 0x7303d5: fn_007303d5(c); return true;
    case 0x7303e3: fn_007303e3(c); return true;
    case 0x7303f0: fn_007303f0(c); return true;
    case 0x730400: fn_00730400(c); return true;
    case 0x730408: fn_00730408(c); return true;
    case 0x73040f: fn_0073040f(c); return true;
    case 0x730415: fn_00730415(c); return true;
    case 0x730418: fn_00730418(c); return true;
    case 0x730420: fn_00730420(c); return true;
    case 0x730430: fn_00730430(c); return true;
    case 0x73043e: fn_0073043e(c); return true;
    case 0x730449: fn_00730449(c); return true;
    case 0x730450: fn_00730450(c); return true;
    case 0x730457: fn_00730457(c); return true;
    case 0x73045d: fn_0073045d(c); return true;
    case 0x730460: fn_00730460(c); return true;
    case 0x730470: fn_00730470(c); return true;
    case 0x73047a: fn_0073047a(c); return true;
    case 0x7304c9: fn_007304c9(c); return true;
    case 0x730520: fn_00730520(c); return true;
    case 0x73052e: fn_0073052e(c); return true;
    case 0x730535: fn_00730535(c); return true;
    case 0x73053c: fn_0073053c(c); return true;
    case 0x73054b: fn_0073054b(c); return true;
    case 0x730552: fn_00730552(c); return true;
    case 0x730561: fn_00730561(c); return true;
    case 0x730570: fn_00730570(c); return true;
    case 0x73057a: fn_0073057a(c); return true;
    case 0x730581: fn_00730581(c); return true;
    case 0x730588: fn_00730588(c); return true;
    default: return false;
    }
}
