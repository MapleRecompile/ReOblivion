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
__attribute__((noinline)) void fn_0077000e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0077000e MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 00770012 INC EDI */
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
    {   /* 00770013 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x770015u; recomp_jump(c, 0x76ffd5u); return; }  /* 00770015 JB 0x76ffd5 */
    c->eip = 0x770015u; recomp_jump(c, 0x770017u); return;
}
__attribute__((noinline)) void fn_00770017(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00770017 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0077001b INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0077001c CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x77001eu; recomp_jump(c, 0x76ff37u); return; }  /* 0077001e JB 0x76ff37 */
    c->eip = 0x77001eu; recomp_jump(c, 0x770024u); return;
}
__attribute__((noinline)) void fn_00770024(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00770024 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00770028 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00770029 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0077002a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0077002b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0077002c MOV dword ptr FS:[0x0],ECX */
    {   /* 00770033 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00770036 RET 0x4 */
}
__attribute__((noinline)) void fn_00770040(X86 *RECOMP_CTX c) {
    {   /* 00770040 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xb49df0u);  /* 00770041 MOV EAX,dword ptr [0xb49df0] */
    {   /* 00770046 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00770047 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00770048 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00770049 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0077004a MOV EBX,ECX */
    {   /* 0077004c CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x770051u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x77004cu; recomp_jump(c, 0x770051u); return;
}
__attribute__((noinline)) void fn_00770051(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 00770051 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00770055 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00770059 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0077005d ADD ESP,0x4 */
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
    {   /* 00770060 CMP EDI,ECX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00770062 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x770066u; recomp_jump(c, 0x770076u); return; }  /* 00770066 JB 0x770076 */
    c->eip = 0x770066u; recomp_jump(c, 0x770068u); return;
}
__attribute__((noinline)) void fn_00770068(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00770068 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0077006c ADD EDX,EDI */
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
    {   /* 0077006e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0077006f MOV ECX,ESI */
    {   /* 00770071 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x770076u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x770071u; recomp_jump(c, 0x770076u); return;
}
__attribute__((noinline)) void fn_00770076(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 00770076 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0077007a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0077007b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0077007c MOV ECX,ESI */
    {   /* 0077007e CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x770083u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x77007eu; recomp_jump(c, 0x770083u); return;
}
__attribute__((noinline)) void fn_00770083(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x3cu));  /* 00770083 MOV ECX,dword ptr [EBX + 0x3c] */
    {   /* 00770086 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00770087 PUSH 0xa41d7c */
        uint32_t v_ = 0xa41d7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0077008c CALL 0x70c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x770091u);
        recomp_call(c, 0x70c220u);
    }
    c->eip = 0x77008cu; recomp_jump(c, 0x770091u); return;
}
__attribute__((noinline)) void fn_00770091(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00770091 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00770095 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00770099 ADD ESP,0x8 */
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
    {   /* 0077009c CMP EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0077009e MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x7700a2u; recomp_jump(c, 0x7700b2u); return; }  /* 007700a2 JB 0x7700b2 */
    c->eip = 0x7700a2u; recomp_jump(c, 0x7700a4u); return;
}
__attribute__((noinline)) void fn_007700a4(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007700a4 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 007700a8 ADD EAX,EDI */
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
    {   /* 007700aa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007700ab MOV ECX,ESI */
    {   /* 007700ad CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7700b2u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7700adu; recomp_jump(c, 0x7700b2u); return;
}
__attribute__((noinline)) void fn_007700b2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 007700b2 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 007700b6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007700b7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007700b8 MOV ECX,ESI */
    {   /* 007700ba CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7700bfu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7700bau; recomp_jump(c, 0x7700bfu); return;
}
__attribute__((noinline)) void fn_007700bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x40u));  /* 007700bf MOV EDX,dword ptr [EBX + 0x40] */
    {   /* 007700c2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007700c3 PUSH 0xa41d70 */
        uint32_t v_ = 0xa41d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007700c8 CALL 0x70c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x7700cdu);
        recomp_call(c, 0x70c260u);
    }
    c->eip = 0x7700c8u; recomp_jump(c, 0x7700cdu); return;
}
__attribute__((noinline)) void fn_007700cd(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007700cd MOVZX EDI,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007700d1 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007700d5 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 007700d9 ADD ESP,0x8 */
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
    {   /* 007700dc CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7700deu; recomp_jump(c, 0x7700eeu); return; }  /* 007700de JB 0x7700ee */
    c->eip = 0x7700deu; recomp_jump(c, 0x7700e0u); return;
}
__attribute__((noinline)) void fn_007700e0(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007700e0 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 007700e4 ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 007700e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007700e7 MOV ECX,ESI */
    {   /* 007700e9 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7700eeu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7700e9u; recomp_jump(c, 0x7700eeu); return;
}
__attribute__((noinline)) void fn_007700ee(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 007700ee LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 007700f2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007700f3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007700f4 MOV ECX,ESI */
    {   /* 007700f6 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7700fbu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7700f6u; recomp_jump(c, 0x7700fbu); return;
}
__attribute__((noinline)) void fn_007700fb(X86 *RECOMP_CTX c) {
    {   /* 007700fb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007700fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007700fd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007700fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007700ff RET 0x4 */
}
__attribute__((noinline)) void fn_00770110(X86 *RECOMP_CTX c) {
    {   /* 00770110 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00770111 MOV ESI,ECX */
    {   /* 00770113 CALL 0x770130 */
        c->r[4] -= 4; wr32(c->r[4], 0x770118u);
        recomp_call(c, 0x770130u);
    }
    c->eip = 0x770113u; recomp_jump(c, 0x770118u); return;
}
__attribute__((noinline)) void fn_00770118(X86 *RECOMP_CTX c) {
    {   /* 00770118 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x77011du; recomp_jump(c, 0x770128u); return; }  /* 0077011d JE 0x770128 */
    c->eip = 0x77011du; recomp_jump(c, 0x77011fu); return;
}
__attribute__((noinline)) void fn_0077011f(X86 *RECOMP_CTX c) {
    {   /* 0077011f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00770120 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x770125u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x770120u; recomp_jump(c, 0x770125u); return;
}
__attribute__((noinline)) void fn_00770125(X86 *RECOMP_CTX c) {
    {   /* 00770125 ADD ESP,0x4 */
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
    c->eip = 0x770125u; recomp_jump(c, 0x770128u); return;
}
__attribute__((noinline)) void fn_00770128(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00770128 MOV EAX,ESI */
    {   /* 0077012a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0077012b RET 0x4 */
}
__attribute__((noinline)) void fn_00770130(X86 *RECOMP_CTX c) {
    {   /* 00770130 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00770131 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa41cf8u));  /* 00770133 MOV dword ptr [ESI],0xa41cf8 */
    {   /* 00770139 CALL 0x76fb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x77013eu);
        recomp_call(c, 0x76fb80u);
    }
    c->eip = 0x770139u; recomp_jump(c, 0x77013eu); return;
}
__attribute__((noinline)) void fn_0077013e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 0077013e MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 00770141 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(0xa41cf4u));  /* 00770142 MOV dword ptr [ESI + 0x44],0xa41cf4 */
    {   /* 00770149 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x77014eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x770149u; recomp_jump(c, 0x77014eu); return;
}
__attribute__((noinline)) void fn_0077014e(X86 *RECOMP_CTX c) {
    {   /* 0077014e ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 00770151 MOV ECX,ESI */
    {   /* 00770153 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x770154u; recomp_jump(c, 0x725190u); return;  /* 00770154 JMP 0x725190 */
}
bool unit_0077000e(X86* c, uint32_t va) {
    switch (va) {
    case 0x77000e: fn_0077000e(c); return true;
    case 0x770017: fn_00770017(c); return true;
    case 0x770024: fn_00770024(c); return true;
    case 0x770040: fn_00770040(c); return true;
    case 0x770051: fn_00770051(c); return true;
    case 0x770068: fn_00770068(c); return true;
    case 0x770076: fn_00770076(c); return true;
    case 0x770083: fn_00770083(c); return true;
    case 0x770091: fn_00770091(c); return true;
    case 0x7700a4: fn_007700a4(c); return true;
    case 0x7700b2: fn_007700b2(c); return true;
    case 0x7700bf: fn_007700bf(c); return true;
    case 0x7700cd: fn_007700cd(c); return true;
    case 0x7700e0: fn_007700e0(c); return true;
    case 0x7700ee: fn_007700ee(c); return true;
    case 0x7700fb: fn_007700fb(c); return true;
    case 0x770110: fn_00770110(c); return true;
    case 0x770118: fn_00770118(c); return true;
    case 0x77011f: fn_0077011f(c); return true;
    case 0x770125: fn_00770125(c); return true;
    case 0x770128: fn_00770128(c); return true;
    case 0x770130: fn_00770130(c); return true;
    case 0x77013e: fn_0077013e(c); return true;
    case 0x77014e: fn_0077014e(c); return true;
    default: return false;
    }
}
