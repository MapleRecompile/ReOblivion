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
__attribute__((noinline)) void fn_0042dbab(X86 *RECOMP_CTX c) {
    {   /* 0042dbab TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x118u), (uint32_t)(0xffffffffu));  /* 0042dbad MOV dword ptr [ESP + 0x118],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x42dbb8u; recomp_jump(c, 0x42dc21u); return; }  /* 0042dbb8 JE 0x42dc21 */
    c->eip = 0x42dbb8u; recomp_jump(c, 0x42dbbau); return;
}
__attribute__((noinline)) void fn_0042dbba(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x24u))) & 0xffu);  /* 0042dbba MOV AL,byte ptr [ESI + 0x24] */
    {   /* 0042dbbd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dbbfu; recomp_jump(c, 0x42dc19u); return; }  /* 0042dbbf JE 0x42dc19 */
    c->eip = 0x42dbbfu; recomp_jump(c, 0x42dbc1u); return;
}
__attribute__((noinline)) void fn_0042dbc1(X86 *RECOMP_CTX c) {
    {   /* 0042dbc1 TEST byte ptr [ESI + 0x18c],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x18cu)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42dbc8u; recomp_jump(c, 0x42dc19u); return; }  /* 0042dbc8 JNE 0x42dc19 */
    c->eip = 0x42dbc8u; recomp_jump(c, 0x42dbcau); return;
}
__attribute__((noinline)) void fn_0042dbca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad5cb0u);  /* 0042dbca MOV ECX,dword ptr [0xad5cb0] */
    {   /* 0042dbd0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42dbd2u; recomp_jump(c, 0x42dbfbu); return; }  /* 0042dbd2 JNE 0x42dbfb */
    c->eip = 0x42dbd2u; recomp_jump(c, 0x42dbd4u); return;
}
__attribute__((noinline)) void fn_0042dbd4(X86 *RECOMP_CTX c) {
    {   /* 0042dbd4 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dbd6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dbdbu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x42dbd6u; recomp_jump(c, 0x42dbdbu); return;
}
__attribute__((noinline)) void fn_0042dbdb(X86 *RECOMP_CTX c) {
    {   /* 0042dbdb ADD ESP,0x4 */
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
    {   /* 0042dbde TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dbe0u; recomp_jump(c, 0x42dbf1u); return; }  /* 0042dbe0 JE 0x42dbf1 */
    c->eip = 0x42dbe0u; recomp_jump(c, 0x42dbe2u); return;
}
__attribute__((noinline)) void fn_0042dbe2(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0042dbe2 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0042dbe8 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x42dbefu; recomp_jump(c, 0x42dbf3u); return;  /* 0042dbef JMP 0x42dbf3 */
}
__attribute__((noinline)) void fn_0042dbf1(X86 *RECOMP_CTX c) {
    {   /* 0042dbf1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42dbf1u; recomp_jump(c, 0x42dbf3u); return;
}
__attribute__((noinline)) void fn_0042dbf3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0042dbf3 MOV ECX,EAX */
    wr32(0xad5cb0u, (uint32_t)(c->r[1]));  /* 0042dbf5 MOV dword ptr [0xad5cb0],ECX */
    c->eip = 0x42dbf5u; recomp_jump(c, 0x42dbfbu); return;
}
__attribute__((noinline)) void fn_0042dbfb(X86 *RECOMP_CTX c) {
    {   /* 0042dbfb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dbfc CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dc01u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x42dbfcu; recomp_jump(c, 0x42dc01u); return;
}
__attribute__((noinline)) void fn_0042dc01(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x124u))) & 0xffffu);  /* 0042dc01 MOV AX,word ptr [ESP + 0x124] */
    {   /* 0042dc09 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dc0cu; recomp_jump(c, 0x42dc15u); return; }  /* 0042dc0c JE 0x42dc15 */
    c->eip = 0x42dc0cu; recomp_jump(c, 0x42dc0eu); return;
}
__attribute__((noinline)) void fn_0042dc0e(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0x174u), (uint16_t)((uint16_t)c->r[0]));  /* 0042dc0e MOV word ptr [ESI + 0x174],AX */
    c->eip = 0x42dc0eu; recomp_jump(c, 0x42dc15u); return;
}
__attribute__((noinline)) void fn_0042dc15(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0042dc15 MOV EAX,ESI */
    c->eip = 0x42dc17u; recomp_jump(c, 0x42dc23u); return;  /* 0042dc17 JMP 0x42dc23 */
}
__attribute__((noinline)) void fn_0042dc19(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042dc19 MOV EAX,dword ptr [ESI] */
    {   /* 0042dc1b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042dc1d MOV ECX,ESI */
    {   /* 0042dc1f CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x42dc21u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42dc1fu; recomp_jump(c, 0x42dc21u); return;
}
__attribute__((noinline)) void fn_0042dc21(X86 *RECOMP_CTX c) {
    {   /* 0042dc21 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42dc21u; recomp_jump(c, 0x42dc23u); return;
}
__attribute__((noinline)) void fn_0042dc23(X86 *RECOMP_CTX c) {
    {   /* 0042dc23 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x42dc23u; recomp_jump(c, 0x42dc24u); return;
}
__attribute__((noinline)) void fn_0042dc24(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10cu));  /* 0042dc24 MOV ECX,dword ptr [ESP + 0x10c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042dc2b MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x108u));  /* 0042dc32 MOV ECX,dword ptr [ESP + 0x108] */
    {   /* 0042dc39 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x42dc3eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x42dc39u; recomp_jump(c, 0x42dc3eu); return;
}
__attribute__((noinline)) void fn_0042dc3e(X86 *RECOMP_CTX c) {
    {   /* 0042dc3e ADD ESP,0x118 */
        uint32_t a_ = c->r[4], b_ = 0x118u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042dc44 RET */
}
__attribute__((noinline)) void fn_0042dc50(X86 *RECOMP_CTX c) {
    {   /* 0042dc50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0042dc51 MOV EBP,ESP */
    {   /* 0042dc53 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042dc56 SUB ESP,0x1c */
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
    {   /* 0042dc59 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dc5a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dc5b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0042dc5c MOV EDI,dword ptr [EBP + 0x8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0042dc5f MOV AL,byte ptr [EDI] */
    {   /* 0042dc61 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042dc63 CMP AL,0x5c */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x5cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0042dc65 MOV dword ptr [ESP + 0xc],ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0042dc69 MOV dword ptr [ESP + 0x10],ESI */
    if (!c->eflags_zf) { c->eip = 0x42dc6du; recomp_jump(c, 0x42dc70u); return; }  /* 0042dc6d JNE 0x42dc70 */
    c->eip = 0x42dc6du; recomp_jump(c, 0x42dc6fu); return;
}
__attribute__((noinline)) void fn_0042dc6f(X86 *RECOMP_CTX c) {
    {   /* 0042dc6f INC EDI */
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
    c->eip = 0x42dc6fu; recomp_jump(c, 0x42dc70u); return;
}
__attribute__((noinline)) void fn_0042dc70(X86 *RECOMP_CTX c) {
    {   /* 0042dc70 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dc72 PUSH 0x9ebeec */
        uint32_t v_ = 0x9ebeecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dc77 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dc78 CALL 0x962760 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dc7du);
        recomp_call(c, 0x962760u);
    }
    c->eip = 0x42dc78u; recomp_jump(c, 0x42dc7du); return;
}
__attribute__((noinline)) void fn_0042dc7d(X86 *RECOMP_CTX c) {
    {   /* 0042dc7d ADD ESP,0xc */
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
    {   /* 0042dc80 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dc82u; recomp_jump(c, 0x42dc98u); return; }  /* 0042dc82 JE 0x42dc98 */
    c->eip = 0x42dc82u; recomp_jump(c, 0x42dc84u); return;
}
__attribute__((noinline)) void fn_0042dc84(X86 *RECOMP_CTX c) {
    {   /* 0042dc84 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dc86 PUSH 0x9f1ac0 */
        uint32_t v_ = 0x9f1ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dc8b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dc8c CALL 0x962760 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dc91u);
        recomp_call(c, 0x962760u);
    }
    c->eip = 0x42dc8cu; recomp_jump(c, 0x42dc91u); return;
}
__attribute__((noinline)) void fn_0042dc91(X86 *RECOMP_CTX c) {
    {   /* 0042dc91 ADD ESP,0xc */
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
    {   /* 0042dc94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42dc96u; recomp_jump(c, 0x42dc9bu); return; }  /* 0042dc96 JNE 0x42dc9b */
    c->eip = 0x42dc96u; recomp_jump(c, 0x42dc98u); return;
}
__attribute__((noinline)) void fn_0042dc98(X86 *RECOMP_CTX c) {
    {   /* 0042dc98 ADD EDI,0x5 */
        uint32_t a_ = c->r[7], b_ = 0x5u;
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
    c->eip = 0x42dc98u; recomp_jump(c, 0x42dc9bu); return;
}
__attribute__((noinline)) void fn_0042dc9b(X86 *RECOMP_CTX c) {
    {   /* 0042dc9b CMP dword ptr [EBP + 0x10],0xffff */
        uint32_t ad_ = (c->r[5] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42dca2u; recomp_jump(c, 0x42dcc9u); return; }  /* 0042dca2 JNE 0x42dcc9 */
    c->eip = 0x42dca2u; recomp_jump(c, 0x42dca4u); return;
}
__attribute__((noinline)) void fn_0042dca4(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0042dca4 MOV EAX,EDI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0042dca6 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0042dca9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x42dca9u; recomp_jump(c, 0x42dcb0u); return;
}
__attribute__((noinline)) void fn_0042dcb0(X86 *RECOMP_CTX c) {
L_0042dcb0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0042dcb0 MOV CL,byte ptr [EAX] */
    {   /* 0042dcb2 INC EAX */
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
    {   /* 0042dcb3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042dcb0u); }  /* 0042dcb5 JNE 0x42dcb0 */
    c->eip = 0x42dcb5u; recomp_jump(c, 0x42dcb7u); return;
}
__attribute__((noinline)) void fn_0042dcb7(X86 *RECOMP_CTX c) {
    {   /* 0042dcb7 SUB EAX,EDX */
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
    c->r[0] = (c->r[0] + c->r[7] + 0xfffffffdu);  /* 0042dcb9 LEA EAX,dword ptr [EAX + EDI*0x1 + -0x3] */
    {   /* 0042dcbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dcbe CALL 0x42a600 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dcc3u);
        recomp_call(c, 0x42a600u);
    }
    c->eip = 0x42dcbeu; recomp_jump(c, 0x42dcc3u); return;
}
__attribute__((noinline)) void fn_0042dcc3(X86 *RECOMP_CTX c) {
    {   /* 0042dcc3 ADD ESP,0x4 */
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
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[0]));  /* 0042dcc6 MOV dword ptr [EBP + 0x10],EAX */
    c->eip = 0x42dcc6u; recomp_jump(c, 0x42dcc9u); return;
}
__attribute__((noinline)) void fn_0042dcc9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0042dcc9 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0042dccd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0042dcce LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0042dcd2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dcd3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dcd4 CALL 0x70a640 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dcd9u);
        recomp_call(c, 0x70a640u);
    }
    c->eip = 0x42dcd4u; recomp_jump(c, 0x42dcd9u); return;
}
__attribute__((noinline)) void fn_0042dcd9(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0xad5cb4u);  /* 0042dcd9 MOV EBX,dword ptr [0xad5cb4] */
    {   /* 0042dcdf ADD ESP,0xc */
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
    {   /* 0042dce2 CMP EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0042dce4 MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x42dce8u; recomp_jump(c, 0x42dd48u); return; }  /* 0042dce8 JE 0x42dd48 */
    c->eip = 0x42dce8u; recomp_jump(c, 0x42dceau); return;
}
__attribute__((noinline)) void fn_0042dcea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0042dcea MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 0042dced XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[3] + 0x174u))) & 0xffffu);  /* 0042dcef MOV AX,word ptr [EBX + 0x174] */
    {   /* 0042dcf6 AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042dcf8 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dcfbu; recomp_jump(c, 0x42dd48u); return; }  /* 0042dcfb JE 0x42dd48 */
    c->eip = 0x42dcfbu; recomp_jump(c, 0x42dcfdu); return;
}
__attribute__((noinline)) void fn_0042dcfd(X86 *RECOMP_CTX c) {
    {   /* 0042dcfd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0042dcfe LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0042dd02 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0042dd03 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0042dd07 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0042dd08 MOV ECX,EBX */
    {   /* 0042dd0a CALL 0x42b730 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dd0fu);
        recomp_call(c, 0x42b730u);
    }
    c->eip = 0x42dd0au; recomp_jump(c, 0x42dd0fu); return;
}
__attribute__((noinline)) void fn_0042dd0f(X86 *RECOMP_CTX c) {
    {   /* 0042dd0f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dd11u; recomp_jump(c, 0x42dd48u); return; }  /* 0042dd11 JE 0x42dd48 */
    c->eip = 0x42dd11u; recomp_jump(c, 0x42dd13u); return;
}
__attribute__((noinline)) void fn_0042dd13(X86 *RECOMP_CTX c) {
    {   /* 0042dd13 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0042dd14 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0042dd18 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0042dd19 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0042dd1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0042dd1e LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0042dd22 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dd23 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0042dd24 MOV ECX,EBX */
    {   /* 0042dd26 CALL 0x42b8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dd2bu);
        recomp_call(c, 0x42b8f0u);
    }
    c->eip = 0x42dd26u; recomp_jump(c, 0x42dd2bu); return;
}
__attribute__((noinline)) void fn_0042dd2b(X86 *RECOMP_CTX c) {
    {   /* 0042dd2b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dd2du; recomp_jump(c, 0x42dd48u); return; }  /* 0042dd2d JE 0x42dd48 */
    c->eip = 0x42dd2du; recomp_jump(c, 0x42dd2fu); return;
}
__attribute__((noinline)) void fn_0042dd2f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0042dd2f MOV EDX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0042dd32 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0042dd36 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dd37 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dd38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dd39 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0042dd3a MOV ECX,EBX */
    {   /* 0042dd3c CALL 0x42d690 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dd41u);
        recomp_call(c, 0x42d690u);
    }
    c->eip = 0x42dd3cu; recomp_jump(c, 0x42dd41u); return;
}
__attribute__((noinline)) void fn_0042dd41(X86 *RECOMP_CTX c) {
    {   /* 0042dd41 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042dd42 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042dd43 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0042dd44 MOV ESP,EBP */
    {   /* 0042dd46 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042dd47 RET */
}
__attribute__((noinline)) void fn_0042dd48(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0xad5cb0u);  /* 0042dd48 MOV EBX,dword ptr [0xad5cb0] */
    {   /* 0042dd4e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dd50u; recomp_jump(c, 0x42ddabu); return; }  /* 0042dd50 JE 0x42ddab */
    c->eip = 0x42dd50u; recomp_jump(c, 0x42dd52u); return;
}
__attribute__((noinline)) void fn_0042dd52(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0042dd52 MOV ESI,dword ptr [EBX] */
    {   /* 0042dd54 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dd56u; recomp_jump(c, 0x42dda4u); return; }  /* 0042dd56 JE 0x42dda4 */
    c->eip = 0x42dd56u; recomp_jump(c, 0x42dd58u); return;
}
__attribute__((noinline)) void fn_0042dd58(X86 *RECOMP_CTX c) {
    {   /* 0042dd58 CMP ESI,dword ptr [ESP + 0x14] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[4] + 0x14u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dd5cu; recomp_jump(c, 0x42dda4u); return; }  /* 0042dd5c JE 0x42dda4 */
    c->eip = 0x42dd5cu; recomp_jump(c, 0x42dd5eu); return;
}
__attribute__((noinline)) void fn_0042dd5e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0042dd5e MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 0042dd61 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0x174u))) & 0xffffu);  /* 0042dd63 MOV CX,word ptr [ESI + 0x174] */
    {   /* 0042dd6a AND ECX,EDX */
        uint32_t r_ = (c->r[1] & c->r[2]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042dd6c TEST CX,CX */
        uint32_t r_ = ((uint16_t)c->r[1] & (uint16_t)c->r[1]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dd6fu; recomp_jump(c, 0x42dda4u); return; }  /* 0042dd6f JE 0x42dda4 */
    c->eip = 0x42dd6fu; recomp_jump(c, 0x42dd71u); return;
}
__attribute__((noinline)) void fn_0042dd71(X86 *RECOMP_CTX c) {
    {   /* 0042dd71 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 0042dd72 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0042dd76 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0042dd77 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0042dd7b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042dd7c MOV ECX,ESI */
    {   /* 0042dd7e CALL 0x42b730 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dd83u);
        recomp_call(c, 0x42b730u);
    }
    c->eip = 0x42dd7eu; recomp_jump(c, 0x42dd83u); return;
}
__attribute__((noinline)) void fn_0042dd83(X86 *RECOMP_CTX c) {
    {   /* 0042dd83 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dd85u; recomp_jump(c, 0x42dda4u); return; }  /* 0042dd85 JE 0x42dda4 */
    c->eip = 0x42dd85u; recomp_jump(c, 0x42dd87u); return;
}
__attribute__((noinline)) void fn_0042dd87(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0042dd87 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0042dd8b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dd8d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0042dd8e LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0042dd92 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 0042dd93 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0042dd97 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dd98 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042dd99 MOV ECX,ESI */
    {   /* 0042dd9b CALL 0x42b8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dda0u);
        recomp_call(c, 0x42b8f0u);
    }
    c->eip = 0x42dd9bu; recomp_jump(c, 0x42dda0u); return;
}
__attribute__((noinline)) void fn_0042dda0(X86 *RECOMP_CTX c) {
    {   /* 0042dda0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42dda2u; recomp_jump(c, 0x42ddb4u); return; }  /* 0042dda2 JNE 0x42ddb4 */
    c->eip = 0x42dda2u; recomp_jump(c, 0x42dda4u); return;
}
__attribute__((noinline)) void fn_0042dda4(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0042dda4 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0042dda7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42dda9u; recomp_jump(c, 0x42dd52u); return; }  /* 0042dda9 JNE 0x42dd52 */
    c->eip = 0x42dda9u; recomp_jump(c, 0x42ddabu); return;
}
__attribute__((noinline)) void fn_0042ddab(X86 *RECOMP_CTX c) {
    {   /* 0042ddab XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042ddad POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042ddae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042ddaf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0042ddb0 MOV ESP,EBP */
    {   /* 0042ddb2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042ddb3 RET */
}
__attribute__((noinline)) void fn_0042ddb4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0042ddb4 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0042ddb7 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0042ddbb MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0042ddbf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ddc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ddc1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ddc2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042ddc3 MOV ECX,ESI */
    wr32(0xad5cb4u, (uint32_t)(c->r[6]));  /* 0042ddc5 MOV dword ptr [0xad5cb4],ESI */
    {   /* 0042ddcb CALL 0x42d690 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ddd0u);
        recomp_call(c, 0x42d690u);
    }
    c->eip = 0x42ddcbu; recomp_jump(c, 0x42ddd0u); return;
}
__attribute__((noinline)) void fn_0042ddd0(X86 *RECOMP_CTX c) {
    {   /* 0042ddd0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042ddd1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042ddd2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0042ddd3 MOV ESP,EBP */
    {   /* 0042ddd5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042ddd6 RET */
}
__attribute__((noinline)) void fn_0042dde0(X86 *RECOMP_CTX c) {
    {   /* 0042dde0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dde1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 0042dde2 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 0042dde6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dde7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0042dde8 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[3] = rd32((c->r[7] + 0xcu));  /* 0042ddec MOV EBX,dword ptr [EDI + 0xc] */
    {   /* 0042ddef XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = shr32_f(c, c->r[3], 0x1fu);  /* 0042ddf1 SHR EBX,0x1f */
    c->r[0] = c->r[1];  /* 0042ddf4 MOV EAX,ECX */
    {   /* 0042ddf6 AND BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042ddf9 SETNE AL */
    c->r[2] = (c->r[5] + c->r[0] * 8u);  /* 0042ddfc LEA EDX,dword ptr [EBP + EAX*0x8] */
    {   /* 0042de00 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    c->r[6] = rd32((c->r[2] * 4u + 0xad5cb8u));  /* 0042de02 MOV ESI,dword ptr [EDX*0x4 + 0xad5cb8] */
    {   /* 0042de09 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42de0bu; recomp_jump(c, 0x42de7cu); return; }  /* 0042de0b JE 0x42de7c */
    c->eip = 0x42de0bu; recomp_jump(c, 0x42de0du); return;
}
__attribute__((noinline)) void fn_0042de0d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x1a0u);  /* 0042de0d LEA EAX,dword ptr [ESI + 0x1a0] */
    {   /* 0042de13 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042de14 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x42de1au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42de14u; recomp_jump(c, 0x42de1au); return;
}
__attribute__((noinline)) void fn_0042de1a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0042de1a MOV EAX,dword ptr [EDI + 0xc] */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0042de1d SHR EAX,0x1f */
    {   /* 0042de20 AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042de22 CMP BL,AL */
        uint32_t a_ = (uint8_t)c->r[3], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)((uint8_t)c->r[0]));  /* 0042de24 MOV byte ptr [ESP + 0x18],AL */
    if (c->eflags_zf) { c->eip = 0x42de28u; recomp_jump(c, 0x42de5au); return; }  /* 0042de28 JE 0x42de5a */
    c->eip = 0x42de28u; recomp_jump(c, 0x42de2au); return;
}
__attribute__((noinline)) void fn_0042de2a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0042de2a MOV ECX,ESI */
    {   /* 0042de2c CALL 0x42bf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x42de31u);
        recomp_call(c, 0x42bf10u);
    }
    c->eip = 0x42de2cu; recomp_jump(c, 0x42de31u); return;
}
__attribute__((noinline)) void fn_0042de31(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0042de31 MOV BL,byte ptr [ESP + 0x18] */
    {   /* 0042de35 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042de37 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042de39 SETNE AL */
    c->r[1] = (c->r[5] + c->r[0] * 8u);  /* 0042de3c LEA ECX,dword ptr [EBP + EAX*0x8] */
    {   /* 0042de40 ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    c->r[6] = rd32((c->r[1] * 4u + 0xad5cb8u));  /* 0042de42 MOV ESI,dword ptr [ECX*0x4 + 0xad5cb8] */
    {   /* 0042de49 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42de4bu; recomp_jump(c, 0x42de83u); return; }  /* 0042de4b JE 0x42de83 */
    c->eip = 0x42de4bu; recomp_jump(c, 0x42de4du); return;
}
__attribute__((noinline)) void fn_0042de4d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x1a0u);  /* 0042de4d LEA EDX,dword ptr [ESI + 0x1a0] */
    {   /* 0042de53 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042de54 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x42de5au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42de54u; recomp_jump(c, 0x42de5au); return;
}
__attribute__((noinline)) void fn_0042de5a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0042de5a MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0042de5e MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0042de62 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042de63 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042de64 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042de65 MOV ECX,ESI */
    {   /* 0042de67 CALL 0x42d7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42de6cu);
        recomp_call(c, 0x42d7c0u);
    }
    c->eip = 0x42de67u; recomp_jump(c, 0x42de6cu); return;
}
__attribute__((noinline)) void fn_0042de6c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0042de6c MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0042de6e MOV EDI,EAX */
    {   /* 0042de70 CALL 0x42bf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x42de75u);
        recomp_call(c, 0x42bf10u);
    }
    c->eip = 0x42de70u; recomp_jump(c, 0x42de75u); return;
}
__attribute__((noinline)) void fn_0042de75(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0042de75 MOV EAX,EDI */
    {   /* 0042de77 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042de78 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042de79 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042de7a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042de7b RET */
}
__attribute__((noinline)) void fn_0042de7c(X86 *RECOMP_CTX c) {
    {   /* 0042de7c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042de7d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042de7e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[1];  /* 0042de7f MOV EAX,ECX */
    {   /* 0042de81 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042de82 RET */
}
__attribute__((noinline)) void fn_0042de83(X86 *RECOMP_CTX c) {
    {   /* 0042de83 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042de84 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042de85 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042de86 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042de88 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042de89 RET */
}
__attribute__((noinline)) void fn_0042de90(X86 *RECOMP_CTX c) {
    {   /* 0042de90 SUB ESP,0x320 */
        uint32_t a_ = c->r[4], b_ = 0x320u;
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
    c->r[0] = rd32(0xad3404u);  /* 0042de96 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x31cu), (uint32_t)(c->r[0]));  /* 0042de9b MOV dword ptr [ESP + 0x31c],EAX */
    {   /* 0042dea2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dea3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x12u;  /* 0042dea5 MOV ECX,0x12 */
    c->r[7] = 0xad5cb8u;  /* 0042deaa MOV EDI,0xad5cb8 */
    rep_stosd(c);  /* 0042deaf STOSD.REP */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad5d10u)) & 0xffu);  /* 0042deb1 MOV AL,byte ptr [0xad5d10] */
    {   /* 0042deb6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x7u), (uint8_t)(0x1u));  /* 0042deb8 MOV byte ptr [ESP + 0x7],0x1 */
    if (!c->eflags_zf) { c->eip = 0x42debdu; recomp_jump(c, 0x42ded5u); return; }  /* 0042debd JNE 0x42ded5 */
    c->eip = 0x42debdu; recomp_jump(c, 0x42debfu); return;
}
__attribute__((noinline)) void fn_0042debf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0042debf MOV AL,0x1 */
    {   /* 0042dec1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x31cu));  /* 0042dec2 MOV ECX,dword ptr [ESP + 0x31c] */
    {   /* 0042dec9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x42deceu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x42dec9u; recomp_jump(c, 0x42deceu); return;
}
__attribute__((noinline)) void fn_0042dece(X86 *RECOMP_CTX c) {
    {   /* 0042dece ADD ESP,0x320 */
        uint32_t a_ = c->r[4], b_ = 0x320u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042ded4 RET */
}
__attribute__((noinline)) void fn_0042ded5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad5d40u);  /* 0042ded5 MOV EAX,dword ptr [0xad5d40] */
    {   /* 0042deda PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dedb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dedc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dedd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dede CALL 0x42c9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dee3u);
        recomp_call(c, 0x42c9a0u);
    }
    c->eip = 0x42dedeu; recomp_jump(c, 0x42dee3u); return;
}
__attribute__((noinline)) void fn_0042dee3(X86 *RECOMP_CTX c) {
    {   /* 0042dee3 ADD ESP,0x4 */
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
    {   /* 0042dee6 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0042dee8 MOV dword ptr [ESP + 0x18],EDI */
    c->eip = 0x42deecu; recomp_jump(c, 0x42def2u); return;  /* 0042deec JMP 0x42def2 */
}
__attribute__((noinline)) void fn_0042deee(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0042deee MOV EDI,dword ptr [ESP + 0x18] */
    c->eip = 0x42deeeu; recomp_jump(c, 0x42def2u); return;
}
__attribute__((noinline)) void fn_0042def2(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x1u);  /* 0042def2 LEA ESI,dword ptr [EDI + 0x1] */
    {   /* 0042def5 CMP ESI,0x18 */
        uint32_t a_ = c->r[6], b_ = 0x18u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0042def8 MOV dword ptr [ESP + 0x1c],ESI */
    if (!c->eflags_cf) { c->eip = 0x42defcu; recomp_jump(c, 0x42df7du); return; }  /* 0042defc JAE 0x42df7d */
    c->eip = 0x42defcu; recomp_jump(c, 0x42defeu); return;
}
__attribute__((noinline)) void fn_0042defe(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7] * 8u;  /* 0042defe LEA EBX,dword ptr [EDI*0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0042df05 MOV dword ptr [ESP + 0x14],EBX */
    c->r[4] = c->r[4];  /* 0042df09 LEA ESP,dword ptr [ESP] */
    c->eip = 0x42df09u; recomp_jump(c, 0x42df10u); return;
}
__attribute__((noinline)) void fn_0042df10(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0xab0980u);  /* 0042df10 LEA ECX,dword ptr [EBX + 0xab0980] */
    c->r[5] = c->r[6] * 8u;  /* 0042df16 LEA EBP,dword ptr [ESI*0x8] */
    {   /* 0042df1d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[5] + 0xab0980u);  /* 0042df1e LEA EDX,dword ptr [EBP + 0xab0980] */
    {   /* 0042df24 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042df25 CALL 0x960e7f */
        c->r[4] -= 4; wr32(c->r[4], 0x42df2au);
        recomp_call(c, 0x960e7fu);
    }
    c->eip = 0x42df25u; recomp_jump(c, 0x42df2au); return;
}
__attribute__((noinline)) void fn_0042df2a(X86 *RECOMP_CTX c) {
    {   /* 0042df2a ADD ESP,0x8 */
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
    {   /* 0042df2d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x42df2fu; recomp_jump(c, 0x42df35u); return; }  /* 0042df2f JGE 0x42df35 */
    c->eip = 0x42df2fu; recomp_jump(c, 0x42df31u); return;
}
__attribute__((noinline)) void fn_0042df31(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[6];  /* 0042df31 MOV EDI,ESI */
    c->r[3] = c->r[5];  /* 0042df33 MOV EBX,EBP */
    c->eip = 0x42df33u; recomp_jump(c, 0x42df35u); return;
}
__attribute__((noinline)) void fn_0042df35(X86 *RECOMP_CTX c) {
    {   /* 0042df35 INC ESI */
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
    {   /* 0042df36 CMP ESI,0x18 */
        uint32_t a_ = c->r[6], b_ = 0x18u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x42df39u; recomp_jump(c, 0x42df10u); return; }  /* 0042df39 JB 0x42df10 */
    c->eip = 0x42df39u; recomp_jump(c, 0x42df3bu); return;
}
__attribute__((noinline)) void fn_0042df3b(X86 *RECOMP_CTX c) {
    {   /* 0042df3b CMP dword ptr [ESP + 0x18],EDI */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x42df3fu; recomp_jump(c, 0x42df79u); return; }  /* 0042df3f JE 0x42df79 */
    c->eip = 0x42df3fu; recomp_jump(c, 0x42df41u); return;
}
__attribute__((noinline)) void fn_0042df41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0042df41 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[6] = rd32((c->r[7] * 8u + 0xab0980u));  /* 0042df45 MOV ESI,dword ptr [EDI*0x8 + 0xab0980] */
    c->r[1] = rd32((c->r[0] + 0xab0980u));  /* 0042df4c MOV ECX,dword ptr [EAX + 0xab0980] */
    c->r[2] = rd32((c->r[0] + 0xab0984u));  /* 0042df52 MOV EDX,dword ptr [EAX + 0xab0984] */
    wr32((c->r[0] + 0xab0980u), (uint32_t)(c->r[6]));  /* 0042df58 MOV dword ptr [EAX + 0xab0980],ESI */
    c->r[6] = rd32((c->r[7] * 8u + 0xab0984u));  /* 0042df5e MOV ESI,dword ptr [EDI*0x8 + 0xab0984] */
    wr32((c->r[0] + 0xab0984u), (uint32_t)(c->r[6]));  /* 0042df65 MOV dword ptr [EAX + 0xab0984],ESI */
    wr32((c->r[7] * 8u + 0xab0980u), (uint32_t)(c->r[1]));  /* 0042df6b MOV dword ptr [EDI*0x8 + 0xab0980],ECX */
    wr32((c->r[7] * 8u + 0xab0984u), (uint32_t)(c->r[2]));  /* 0042df72 MOV dword ptr [EDI*0x8 + 0xab0984],EDX */
    c->eip = 0x42df72u; recomp_jump(c, 0x42df79u); return;
}
__attribute__((noinline)) void fn_0042df79(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0042df79 MOV ESI,dword ptr [ESP + 0x1c] */
    c->eip = 0x42df79u; recomp_jump(c, 0x42df7du); return;
}
__attribute__((noinline)) void fn_0042df7d(X86 *RECOMP_CTX c) {
    {   /* 0042df7d CMP ESI,0x17 */
        uint32_t a_ = c->r[6], b_ = 0x17u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0042df80 MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_cf) { c->eip = 0x42df84u; recomp_jump(c, 0x42deeeu); return; }  /* 0042df84 JB 0x42deee */
    c->eip = 0x42df84u; recomp_jump(c, 0x42df8au); return;
}
__attribute__((noinline)) void fn_0042df8a(X86 *RECOMP_CTX c) {
    {   /* 0042df8a CALL dword ptr [0x9eb0bc] */
        uint32_t t_ = rd32(0x9eb0bcu);
        c->r[4] -= 4; wr32(c->r[4], 0x42df90u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42df8au; recomp_jump(c, 0x42df90u); return;
}
__attribute__((noinline)) void fn_0042df90(X86 *RECOMP_CTX c) {
    {   /* 0042df90 PUSH 0x9f1f34 */
        uint32_t v_ = 0x9f1f34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0042df95 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0042df99 CALL 0x404740 */
        c->r[4] -= 4; wr32(c->r[4], 0x42df9eu);
        recomp_call(c, 0x404740u);
    }
    c->eip = 0x42df99u; recomp_jump(c, 0x42df9eu); return;
}
__attribute__((noinline)) void fn_0042df9e(X86 *RECOMP_CTX c) {
    {   /* 0042df9e ADD ESP,0x4 */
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
    {   /* 0042dfa1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dfa3 PUSH 0x8000 */
        uint32_t v_ = 0x8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0042dfa8 MOV ECX,0xaae940 */
    {   /* 0042dfad CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dfb2u);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x42dfadu; recomp_jump(c, 0x42dfb2u); return;
}
__attribute__((noinline)) void fn_0042dfb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad5d38u);  /* 0042dfb2 MOV ECX,dword ptr [0xad5d38] */
    c->r[5] = c->r[0];  /* 0042dfb8 MOV EBP,EAX */
    c->r[2] = c->r[5];  /* 0042dfba MOV EDX,EBP */
    c->r[4] = c->r[4];  /* 0042dfbc LEA ESP,dword ptr [ESP] */
    c->eip = 0x42dfbcu; recomp_jump(c, 0x42dfc0u); return;
}
__attribute__((noinline)) void fn_0042dfc0(X86 *RECOMP_CTX c) {
L_0042dfc0: ;
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0042dfc0 MOV AL,byte ptr [ECX] */
    {   /* 0042dfc2 INC ECX */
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
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[0]));  /* 0042dfc3 MOV byte ptr [EDX],AL */
    {   /* 0042dfc5 INC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042dfc6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042dfc0u); }  /* 0042dfc8 JNE 0x42dfc0 */
    c->eip = 0x42dfc8u; recomp_jump(c, 0x42dfcau); return;
}
__attribute__((noinline)) void fn_0042dfca(X86 *RECOMP_CTX c) {
    {   /* 0042dfca PUSH 0xae7b20 */
        uint32_t v_ = 0xae7b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x22cu);  /* 0042dfcf LEA EAX,dword ptr [ESP + 0x22c] */
    {   /* 0042dfd6 PUSH 0x9f1f24 */
        uint32_t v_ = 0x9f1f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dfdb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dfdc CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dfe1u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x42dfdcu; recomp_jump(c, 0x42dfe1u); return;
}
__attribute__((noinline)) void fn_0042dfe1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x234u);  /* 0042dfe1 LEA ECX,dword ptr [ESP + 0x234] */
    {   /* 0042dfe8 PUSH 0x9eb488 */
        uint32_t v_ = 0x9eb488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dfed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dfee CALL 0x960e6c */
        c->r[4] -= 4; wr32(c->r[4], 0x42dff3u);
        recomp_call(c, 0x960e6cu);
    }
    c->eip = 0x42dfeeu; recomp_jump(c, 0x42dff3u); return;
}
__attribute__((noinline)) void fn_0042dff3(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0042dff3 MOV EBX,EAX */
    {   /* 0042dff5 ADD ESP,0x14 */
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
    {   /* 0042dff8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42dffau; recomp_jump(c, 0x42e162u); return; }  /* 0042dffa JE 0x42e162 */
    c->eip = 0x42dffau; recomp_jump(c, 0x42e000u); return;
}
__attribute__((noinline)) void fn_0042e000(X86 *RECOMP_CTX c) {
    {   /* 0042e000 TEST byte ptr [EBX + 0xc],0x10 */
        uint32_t r_ = (rd8((c->r[3] + 0xcu)) & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e004u; recomp_jump(c, 0x42e162u); return; }  /* 0042e004 JNE 0x42e162 */
    c->eip = 0x42e004u; recomp_jump(c, 0x42e00au); return;
}
__attribute__((noinline)) void fn_0042e00a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0042e00a LEA EBX,dword ptr [EBX] */
    c->eip = 0x42e00au; recomp_jump(c, 0x42e010u); return;
}
__attribute__((noinline)) void fn_0042e010(X86 *RECOMP_CTX c) {
    {   /* 0042e010 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0042e011 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0042e015 PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e01a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e01b CALL 0x960d8a */
        c->r[4] -= 4; wr32(c->r[4], 0x42e020u);
        recomp_call(c, 0x960d8au);
    }
    c->eip = 0x42e01bu; recomp_jump(c, 0x42e020u); return;
}
__attribute__((noinline)) void fn_0042e020(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 0042e020 MOV AL,byte ptr [ESP + 0x2c] */
    {   /* 0042e024 ADD ESP,0xc */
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
    {   /* 0042e027 CMP AL,0x23 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e029u; recomp_jump(c, 0x42e158u); return; }  /* 0042e029 JE 0x42e158 */
    c->eip = 0x42e029u; recomp_jump(c, 0x42e02fu); return;
}
__attribute__((noinline)) void fn_0042e02f(X86 *RECOMP_CTX c) {
    {   /* 0042e02f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e031u; recomp_jump(c, 0x42e158u); return; }  /* 0042e031 JE 0x42e158 */
    c->eip = 0x42e031u; recomp_jump(c, 0x42e037u); return;
}
__attribute__((noinline)) void fn_0042e037(X86 *RECOMP_CTX c) {
    {   /* 0042e037 CMP AL,0xa */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e039u; recomp_jump(c, 0x42e158u); return; }  /* 0042e039 JE 0x42e158 */
    c->eip = 0x42e039u; recomp_jump(c, 0x42e03fu); return;
}
__attribute__((noinline)) void fn_0042e03f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 0042e03f LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0042e043 PUSH 0x9f1f1c */
        uint32_t v_ = 0x9f1f1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e048 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e049 CALL 0x9628f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e04eu);
        recomp_call(c, 0x9628f0u);
    }
    c->eip = 0x42e049u; recomp_jump(c, 0x42e04eu); return;
}
__attribute__((noinline)) void fn_0042e04e(X86 *RECOMP_CTX c) {
    {   /* 0042e04e ADD ESP,0x8 */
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
    {   /* 0042e051 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e053u; recomp_jump(c, 0x42e06fu); return; }  /* 0042e053 JNE 0x42e06f */
    c->eip = 0x42e053u; recomp_jump(c, 0x42e055u); return;
}
__attribute__((noinline)) void fn_0042e055(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0042e055 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0042e059 PUSH 0x9f1f14 */
        uint32_t v_ = 0x9f1f14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e05e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e05f CALL 0x9628f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e064u);
        recomp_call(c, 0x9628f0u);
    }
    c->eip = 0x42e05fu; recomp_jump(c, 0x42e064u); return;
}
__attribute__((noinline)) void fn_0042e064(X86 *RECOMP_CTX c) {
    {   /* 0042e064 ADD ESP,0x8 */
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
    {   /* 0042e067 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e069u; recomp_jump(c, 0x42e158u); return; }  /* 0042e069 JE 0x42e158 */
    c->eip = 0x42e069u; recomp_jump(c, 0x42e06fu); return;
}
__attribute__((noinline)) void fn_0042e06f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0x9f1f0cu);  /* 0042e06f MOV EDX,dword ptr [0x9f1f0c] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0042e075 MOV dword ptr [EAX],EDX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0x9f1f10u)) & 0xffu);  /* 0042e077 MOV CL,byte ptr [0x9f1f10] */
    wr8((c->r[0] + 0x4u), (uint8_t)((uint8_t)c->r[1]));  /* 0042e07d MOV byte ptr [EAX + 0x4],CL */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(0x9ebef0u)) & 0xffffu);  /* 0042e080 MOV AX,word ptr [0x9ebef0] */
    c->r[2] = rd32(0x9ebeecu);  /* 0042e086 MOV EDX,dword ptr [0x9ebeec] */
    wr16((c->r[4] + 0x128u), (uint16_t)((uint16_t)c->r[0]));  /* 0042e08c MOV word ptr [ESP + 0x128],AX */
    c->r[0] = (c->r[4] + 0x20u);  /* 0042e094 LEA EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x124u), (uint32_t)(c->r[2]));  /* 0042e098 MOV dword ptr [ESP + 0x124],EDX */
    c->r[2] = c->r[0];  /* 0042e09f MOV EDX,EAX */
    c->eip = 0x42e09fu; recomp_jump(c, 0x42e0a1u); return;
}
__attribute__((noinline)) void fn_0042e0a1(X86 *RECOMP_CTX c) {
L_0042e0a1: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0042e0a1 MOV CL,byte ptr [EAX] */
    {   /* 0042e0a3 INC EAX */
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
    {   /* 0042e0a4 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042e0a1u); }  /* 0042e0a6 JNE 0x42e0a1 */
    c->eip = 0x42e0a6u; recomp_jump(c, 0x42e0a8u); return;
}
__attribute__((noinline)) void fn_0042e0a8(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0x124u);  /* 0042e0a8 LEA EDI,dword ptr [ESP + 0x124] */
    {   /* 0042e0af SUB EAX,EDX */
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
    {   /* 0042e0b1 DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42e0b1u; recomp_jump(c, 0x42e0b2u); return;
}
__attribute__((noinline)) void fn_0042e0b2(X86 *RECOMP_CTX c) {
L_0042e0b2: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 0042e0b2 MOV CL,byte ptr [EDI + 0x1] */
    {   /* 0042e0b5 INC EDI */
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
    {   /* 0042e0b6 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042e0b2u); }  /* 0042e0b8 JNE 0x42e0b2 */
    c->eip = 0x42e0b8u; recomp_jump(c, 0x42e0bau); return;
}
__attribute__((noinline)) void fn_0042e0ba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0042e0ba MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0042e0bc SHR ECX,0x2 */
    c->r[6] = c->r[2];  /* 0042e0bf MOV ESI,EDX */
    rep_movsd(c);  /* 0042e0c1 MOVSD.REP */
    c->r[1] = c->r[0];  /* 0042e0c3 MOV ECX,EAX */
    {   /* 0042e0c5 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0042e0c8 MOVSB.REP */
    c->r[1] = (c->r[4] + 0x124u);  /* 0042e0ca LEA ECX,dword ptr [ESP + 0x124] */
    {   /* 0042e0d1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e0d3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e0d4 CALL 0x961409 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e0d9u);
        recomp_call(c, 0x961409u);
    }
    c->eip = 0x42e0d4u; recomp_jump(c, 0x42e0d9u); return;
}
__attribute__((noinline)) void fn_0042e0d9(X86 *RECOMP_CTX c) {
    {   /* 0042e0d9 ADD ESP,0x8 */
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
    {   /* 0042e0dc CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x42e0dfu; recomp_jump(c, 0x42e158u); return; }  /* 0042e0df JE 0x42e158 */
    c->eip = 0x42e0dfu; recomp_jump(c, 0x42e0e1u); return;
}
__attribute__((noinline)) void fn_0042e0e1(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 0042e0e1 MOV EAX,EBP */
    c->r[2] = (c->r[0] + 0x1u);  /* 0042e0e3 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x42e0e3u; recomp_jump(c, 0x42e0e6u); return;
}
__attribute__((noinline)) void fn_0042e0e6(X86 *RECOMP_CTX c) {
L_0042e0e6: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0042e0e6 MOV CL,byte ptr [EAX] */
    {   /* 0042e0e8 INC EAX */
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
    {   /* 0042e0e9 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042e0e6u); }  /* 0042e0eb JNE 0x42e0e6 */
    c->eip = 0x42e0ebu; recomp_jump(c, 0x42e0edu); return;
}
__attribute__((noinline)) void fn_0042e0ed(X86 *RECOMP_CTX c) {
    {   /* 0042e0ed SUB EAX,EDX */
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
    {   /* 0042e0ef CMP byte ptr [EAX + EBP*0x1 + -0x2],0xa */
        uint32_t ad_ = (c->r[0] + c->r[5] + 0xfffffffeu);
        uint32_t a_ = rd8(ad_), b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e0f4u; recomp_jump(c, 0x42e10du); return; }  /* 0042e0f4 JNE 0x42e10d */
    c->eip = 0x42e0f4u; recomp_jump(c, 0x42e0f6u); return;
}
__attribute__((noinline)) void fn_0042e0f6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 0042e0f6 MOV EAX,EBP */
    c->r[2] = (c->r[0] + 0x1u);  /* 0042e0f8 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x42e0fbu; recomp_jump(c, 0x42e100u); return;  /* 0042e0fb JMP 0x42e100 */
}
__attribute__((noinline)) void fn_0042e100(X86 *RECOMP_CTX c) {
L_0042e100: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0042e100 MOV CL,byte ptr [EAX] */
    {   /* 0042e102 INC EAX */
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
    {   /* 0042e103 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042e100u); }  /* 0042e105 JNE 0x42e100 */
    c->eip = 0x42e105u; recomp_jump(c, 0x42e107u); return;
}
__attribute__((noinline)) void fn_0042e107(X86 *RECOMP_CTX c) {
    {   /* 0042e107 SUB EAX,EDX */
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
    wr8((c->r[0] + c->r[5] + 0xfffffffeu), (uint8_t)((uint8_t)c->r[1]));  /* 0042e109 MOV byte ptr [EAX + EBP*0x1 + -0x2],CL */
    c->eip = 0x42e109u; recomp_jump(c, 0x42e10du); return;
}
__attribute__((noinline)) void fn_0042e10d(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[5];  /* 0042e10d MOV EDI,EBP */
    {   /* 0042e10f DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42e10fu; recomp_jump(c, 0x42e110u); return;
}
__attribute__((noinline)) void fn_0042e110(X86 *RECOMP_CTX c) {
L_0042e110: ;
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 0042e110 MOV AL,byte ptr [EDI + 0x1] */
    {   /* 0042e113 INC EDI */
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
    {   /* 0042e114 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042e110u); }  /* 0042e116 JNE 0x42e110 */
    c->eip = 0x42e116u; recomp_jump(c, 0x42e118u); return;
}
__attribute__((noinline)) void fn_0042e118(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16(0x9f1f08u)) & 0xffffu);  /* 0042e118 MOV DX,word ptr [0x9f1f08] */
    wr16(c->r[7], (uint16_t)((uint16_t)c->r[2]));  /* 0042e11f MOV word ptr [EDI],DX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0x9f1f0au)) & 0xffu);  /* 0042e122 MOV AL,byte ptr [0x9f1f0a] */
    wr8((c->r[7] + 0x2u), (uint8_t)((uint8_t)c->r[0]));  /* 0042e127 MOV byte ptr [EDI + 0x2],AL */
    c->r[0] = (c->r[4] + 0x20u);  /* 0042e12a LEA EAX,dword ptr [ESP + 0x20] */
    c->r[2] = c->r[0];  /* 0042e12e MOV EDX,EAX */
    c->eip = 0x42e12eu; recomp_jump(c, 0x42e130u); return;
}
__attribute__((noinline)) void fn_0042e130(X86 *RECOMP_CTX c) {
L_0042e130: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0042e130 MOV CL,byte ptr [EAX] */
    {   /* 0042e132 INC EAX */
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
    {   /* 0042e133 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042e130u); }  /* 0042e135 JNE 0x42e130 */
    c->eip = 0x42e135u; recomp_jump(c, 0x42e137u); return;
}
__attribute__((noinline)) void fn_0042e137(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[5];  /* 0042e137 MOV EDI,EBP */
    {   /* 0042e139 SUB EAX,EDX */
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
    {   /* 0042e13b DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 0042e13c LEA ESP,dword ptr [ESP] */
    c->eip = 0x42e13cu; recomp_jump(c, 0x42e140u); return;
}
__attribute__((noinline)) void fn_0042e140(X86 *RECOMP_CTX c) {
L_0042e140: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 0042e140 MOV CL,byte ptr [EDI + 0x1] */
    {   /* 0042e143 INC EDI */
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
    {   /* 0042e144 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042e140u); }  /* 0042e146 JNE 0x42e140 */
    c->eip = 0x42e146u; recomp_jump(c, 0x42e148u); return;
}
__attribute__((noinline)) void fn_0042e148(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0042e148 MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0042e14a SHR ECX,0x2 */
    c->r[6] = c->r[2];  /* 0042e14d MOV ESI,EDX */
    rep_movsd(c);  /* 0042e14f MOVSD.REP */
    c->r[1] = c->r[0];  /* 0042e151 MOV ECX,EAX */
    {   /* 0042e153 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0042e156 MOVSB.REP */
    c->eip = 0x42e156u; recomp_jump(c, 0x42e158u); return;
}
__attribute__((noinline)) void fn_0042e158(X86 *RECOMP_CTX c) {
    {   /* 0042e158 TEST byte ptr [EBX + 0xc],0x10 */
        uint32_t r_ = (rd8((c->r[3] + 0xcu)) & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e15cu; recomp_jump(c, 0x42e010u); return; }  /* 0042e15c JE 0x42e010 */
    c->eip = 0x42e15cu; recomp_jump(c, 0x42e162u); return;
}
__attribute__((noinline)) void fn_0042e162(X86 *RECOMP_CTX c) {
    {   /* 0042e162 PUSH 0x9ed97c */
        uint32_t v_ = 0x9ed97cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e167 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e168 CALL 0x961a02 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e16du);
        recomp_call(c, 0x961a02u);
    }
    c->eip = 0x42e168u; recomp_jump(c, 0x42e16du); return;
}
__attribute__((noinline)) void fn_0042e16d(X86 *RECOMP_CTX c) {
    {   /* 0042e16d ADD ESP,0x8 */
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
    {   /* 0042e170 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e172u; recomp_jump(c, 0x42e1e2u); return; }  /* 0042e172 JE 0x42e1e2 */
    c->eip = 0x42e172u; recomp_jump(c, 0x42e174u); return;
}
__attribute__((noinline)) void fn_0042e174(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0042e174 MOV ECX,EAX */
    c->eip = 0x42e174u; recomp_jump(c, 0x42e176u); return;
}
__attribute__((noinline)) void fn_0042e176(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0042e176 MOV AL,byte ptr [ECX] */
    {   /* 0042e178 CMP AL,0x20 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e17au; recomp_jump(c, 0x42e184u); return; }  /* 0042e17a JE 0x42e184 */
    c->eip = 0x42e17au; recomp_jump(c, 0x42e17cu); return;
}
__attribute__((noinline)) void fn_0042e17c(X86 *RECOMP_CTX c) {
    {   /* 0042e17c CMP AL,0x9 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e17eu; recomp_jump(c, 0x42e184u); return; }  /* 0042e17e JE 0x42e184 */
    c->eip = 0x42e17eu; recomp_jump(c, 0x42e180u); return;
}
__attribute__((noinline)) void fn_0042e180(X86 *RECOMP_CTX c) {
    {   /* 0042e180 CMP AL,0xa */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e182u; recomp_jump(c, 0x42e187u); return; }  /* 0042e182 JNE 0x42e187 */
    c->eip = 0x42e182u; recomp_jump(c, 0x42e184u); return;
}
__attribute__((noinline)) void fn_0042e184(X86 *RECOMP_CTX c) {
    {   /* 0042e184 INC ECX */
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
    c->eip = 0x42e185u; recomp_jump(c, 0x42e176u); return;  /* 0042e185 JMP 0x42e176 */
}
__attribute__((noinline)) void fn_0042e187(X86 *RECOMP_CTX c) {
    {   /* 0042e187 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e189 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e18b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e18c CALL 0x42db10 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e191u);
        recomp_call(c, 0x42db10u);
    }
    c->eip = 0x42e18cu; recomp_jump(c, 0x42e191u); return;
}
__attribute__((noinline)) void fn_0042e191(X86 *RECOMP_CTX c) {
    {   /* 0042e191 ADD ESP,0xc */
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
    {   /* 0042e194 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e196u; recomp_jump(c, 0x42e1cau); return; }  /* 0042e196 JE 0x42e1ca */
    c->eip = 0x42e196u; recomp_jump(c, 0x42e198u); return;
}
__attribute__((noinline)) void fn_0042e198(X86 *RECOMP_CTX c) {
    {   /* 0042e198 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[3];  /* 0042e19a LEA EBX,dword ptr [EBX] */
    c->eip = 0x42e19au; recomp_jump(c, 0x42e1a0u); return;
}
__attribute__((noinline)) void fn_0042e1a0(X86 *RECOMP_CTX c) {
    c->r[2] = 0x1u;  /* 0042e1a0 MOV EDX,0x1 */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 0042e1a5 SHL EDX,CL */
    {   /* 0042e1a7 TEST word ptr [EAX + 0x174],DX */
        uint32_t r_ = (rd16((c->r[0] + 0x174u)) & (uint16_t)c->r[2]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e1aeu; recomp_jump(c, 0x42e1c2u); return; }  /* 0042e1ae JE 0x42e1c2 */
    c->eip = 0x42e1aeu; recomp_jump(c, 0x42e1b0u); return;
}
__attribute__((noinline)) void fn_0042e1b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] * 4u + 0xad5cb8u));  /* 0042e1b0 MOV EDX,dword ptr [ECX*0x4 + 0xad5cb8] */
    {   /* 0042e1b7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e1b9u; recomp_jump(c, 0x42e1c2u); return; }  /* 0042e1b9 JNE 0x42e1c2 */
    c->eip = 0x42e1b9u; recomp_jump(c, 0x42e1bbu); return;
}
__attribute__((noinline)) void fn_0042e1bb(X86 *RECOMP_CTX c) {
    wr32((c->r[1] * 4u + 0xad5cb8u), (uint32_t)(c->r[0]));  /* 0042e1bb MOV dword ptr [ECX*0x4 + 0xad5cb8],EAX */
    c->eip = 0x42e1bbu; recomp_jump(c, 0x42e1c2u); return;
}
__attribute__((noinline)) void fn_0042e1c2(X86 *RECOMP_CTX c) {
    {   /* 0042e1c2 INC ECX */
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
    {   /* 0042e1c3 CMP ECX,0x9 */
        uint32_t a_ = c->r[1], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x42e1c6u; recomp_jump(c, 0x42e1a0u); return; }  /* 0042e1c6 JB 0x42e1a0 */
    c->eip = 0x42e1c6u; recomp_jump(c, 0x42e1c8u); return;
}
__attribute__((noinline)) void fn_0042e1c8(X86 *RECOMP_CTX c) {
    c->eip = 0x42e1c8u; recomp_jump(c, 0x42e1cfu); return;  /* 0042e1c8 JMP 0x42e1cf */
}
__attribute__((noinline)) void fn_0042e1ca(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0042e1ca MOV byte ptr [ESP + 0x13],0x0 */
    c->eip = 0x42e1cau; recomp_jump(c, 0x42e1cfu); return;
}
__attribute__((noinline)) void fn_0042e1cf(X86 *RECOMP_CTX c) {
    {   /* 0042e1cf PUSH 0x9ed97c */
        uint32_t v_ = 0x9ed97cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e1d4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e1d6 CALL 0x961a02 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e1dbu);
        recomp_call(c, 0x961a02u);
    }
    c->eip = 0x42e1d6u; recomp_jump(c, 0x42e1dbu); return;
}
__attribute__((noinline)) void fn_0042e1db(X86 *RECOMP_CTX c) {
    {   /* 0042e1db ADD ESP,0x8 */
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
    {   /* 0042e1de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e1e0u; recomp_jump(c, 0x42e174u); return; }  /* 0042e1e0 JNE 0x42e174 */
    c->eip = 0x42e1e0u; recomp_jump(c, 0x42e1e2u); return;
}
__attribute__((noinline)) void fn_0042e1e2(X86 *RECOMP_CTX c) {
    {   /* 0042e1e2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0042e1e3 MOV ECX,0xaae940 */
    {   /* 0042e1e8 CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e1edu);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x42e1e8u; recomp_jump(c, 0x42e1edu); return;
}
__attribute__((noinline)) void fn_0042e1ed(X86 *RECOMP_CTX c) {
    {   /* 0042e1ed CALL dword ptr [0x9eb0bc] */
        uint32_t t_ = rd32(0x9eb0bcu);
        c->r[4] -= 4; wr32(c->r[4], 0x42e1f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e1edu; recomp_jump(c, 0x42e1f3u); return;
}
__attribute__((noinline)) void fn_0042e1f3(X86 *RECOMP_CTX c) {
    {   /* 0042e1f3 SUB EAX,dword ptr [ESP + 0x14] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x14u));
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
    {   /* 0042e1f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0042e1f9 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0042e1fd FILD dword ptr [ESP + 0x14] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x42e201u; recomp_jump(c, 0x42e209u); return; }  /* 0042e201 JGE 0x42e209 */
    c->eip = 0x42e201u; recomp_jump(c, 0x42e203u); return;
}
__attribute__((noinline)) void fn_0042e203(X86 *RECOMP_CTX c) {
    {   /* 0042e203 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x42e203u; recomp_jump(c, 0x42e209u); return;
}
__attribute__((noinline)) void fn_0042e209(X86 *RECOMP_CTX c) {
    {   /* 0042e209 FMUL float ptr [0x9ebf1c] */
        double v_ = (double)rdf32(0x9ebf1cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0042e20f SUB ESP,0x8 */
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
    {   /* 0042e212 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0042e215 PUSH 0x9f1ed8 */
        uint32_t v_ = 0x9f1ed8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e21a CALL 0x404740 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e21fu);
        recomp_call(c, 0x404740u);
    }
    c->eip = 0x42e21au; recomp_jump(c, 0x42e21fu); return;
}
__attribute__((noinline)) void fn_0042e21f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x338u));  /* 0042e21f MOV ECX,dword ptr [ESP + 0x338] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1fu))) & 0xffu);  /* 0042e226 MOV AL,byte ptr [ESP + 0x1f] */
    {   /* 0042e22a ADD ESP,0xc */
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
    {   /* 0042e22d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042e22e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042e22f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042e230 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042e231 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x42e236u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x42e231u; recomp_jump(c, 0x42e236u); return;
}
__attribute__((noinline)) void fn_0042e236(X86 *RECOMP_CTX c) {
    {   /* 0042e236 ADD ESP,0x320 */
        uint32_t a_ = c->r[4], b_ = 0x320u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e23c RET */
}
__attribute__((noinline)) void fn_0042e250(X86 *RECOMP_CTX c) {
    {   /* 0042e250 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e251 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e252 MOV ESI,ECX */
    {   /* 0042e254 CALL 0x475cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e259u);
        recomp_call(c, 0x475cb0u);
    }
    c->eip = 0x42e254u; recomp_jump(c, 0x42e259u); return;
}
__attribute__((noinline)) void fn_0042e259(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0042e259 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042e25d MOV ECX,dword ptr [ESP + 0x10] */
    c->r[7] = rd32(0x9eb130u);  /* 0042e261 MOV EDI,dword ptr [0x9eb130] */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0042e267 MOV dword ptr [ESI + 0x1c],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0042e26a MOV EAX,dword ptr [ESP + 0x14] */
    wr32(c->r[6], (uint32_t)(0x9f20fcu));  /* 0042e26e MOV dword ptr [ESI],0x9f20fc */
    {   /* 0042e274 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 0042e276 MOV dword ptr [ESI + 0x20],ECX */
    c->r[2] = rd32((c->r[6] + 0x20u));  /* 0042e279 MOV EDX,dword ptr [ESI + 0x20] */
    {   /* 0042e27c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e27d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e27e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 0042e280 MOV dword ptr [ESI + 0x24],EAX */
    {   /* 0042e283 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x42e285u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e283u; recomp_jump(c, 0x42e285u); return;
}
__attribute__((noinline)) void fn_0042e285(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 0042e285 MOV dword ptr [ESI + 0x28],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0042e288 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 0042e28c MOV dword ptr [ESI + 0x2c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0042e28f MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0042e293 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 0042e296 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e298 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e299 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e29a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0042e29c MOV dword ptr [ESI + 0x30],EAX */
    {   /* 0042e29f CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x42e2a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e29fu; recomp_jump(c, 0x42e2a1u); return;
}
__attribute__((noinline)) void fn_0042e2a1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 0042e2a1 MOV dword ptr [ESI + 0x34],EAX */
    c->r[0] = 0x1u;  /* 0042e2a4 MOV EAX,0x1 */
    {   /* 0042e2a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0042e2ab MOV dword ptr [ESI + 0x38],EAX */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0042e2ae MOV EDX,dword ptr [ESI + 0x38] */
    {   /* 0042e2b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e2b2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e2b3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 0042e2b5 MOV dword ptr [ESI + 0x3c],EAX */
    {   /* 0042e2b8 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x42e2bau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e2b8u; recomp_jump(c, 0x42e2bau); return;
}
__attribute__((noinline)) void fn_0042e2ba(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 0042e2ba MOV dword ptr [ESI + 0x40],EAX */
    {   /* 0042e2bd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0042e2be MOV EAX,ESI */
    {   /* 0042e2c0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0042e2c1 RET 0x14 */
}
__attribute__((noinline)) void fn_0042e2d0(X86 *RECOMP_CTX c) {
    {   /* 0042e2d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e2d1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0042e2d3 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 0042e2d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0x9eb090u);  /* 0042e2d7 MOV EDI,dword ptr [0x9eb090] */
    {   /* 0042e2dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9f20fcu));  /* 0042e2de MOV dword ptr [ESI],0x9f20fc */
    wr32((c->r[6] + 0x1cu), (uint32_t)(0x0u));  /* 0042e2e4 MOV dword ptr [ESI + 0x1c],0x0 */
    {   /* 0042e2eb CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x42e2edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e2ebu; recomp_jump(c, 0x42e2edu); return;
}
__attribute__((noinline)) void fn_0042e2ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0042e2ed MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 0042e2f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e2f1 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x42e2f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e2f1u; recomp_jump(c, 0x42e2f3u); return;
}
__attribute__((noinline)) void fn_0042e2f3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x28u));  /* 0042e2f3 MOV EDX,dword ptr [ESI + 0x28] */
    {   /* 0042e2f6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e2f7 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x42e2f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e2f7u; recomp_jump(c, 0x42e2f9u); return;
}
__attribute__((noinline)) void fn_0042e2f9(X86 *RECOMP_CTX c) {
    {   /* 0042e2f9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[6];  /* 0042e2fa MOV ECX,ESI */
    {   /* 0042e2fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x42e2fdu; recomp_jump(c, 0x475e60u); return;  /* 0042e2fd JMP 0x475e60 */
}
__attribute__((noinline)) void fn_0042e310(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0042e310 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0042e314 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0x9eb078u);  /* 0042e315 MOV EBX,dword ptr [0x9eb078] */
    {   /* 0042e31b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e31c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e31d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0x9eb0b4u);  /* 0042e31e MOV EDI,dword ptr [0x9eb0b4] */
    c->r[6] = (c->r[0] + 0x38u);  /* 0042e324 LEA ESI,dword ptr [EAX + 0x38] */
    c->r[5] = (c->r[0] + 0x2cu);  /* 0042e327 LEA EBP,dword ptr [EAX + 0x2c] */
    c->r[3] = c->r[3];  /* 0042e32a LEA EBX,dword ptr [EBX] */
    c->eip = 0x42e32au; recomp_jump(c, 0x42e330u); return;
}
__attribute__((noinline)) void fn_0042e330(X86 *RECOMP_CTX c) {
    {   /* 0042e330 ADD EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0042e333 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0042e336 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e338 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e339 CALL dword ptr [0x9eb0b8] */
        uint32_t t_ = rd32(0x9eb0b8u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e33fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e339u; recomp_jump(c, 0x42e33fu); return;
}
__attribute__((noinline)) void fn_0042e33f(X86 *RECOMP_CTX c) {
    {   /* 0042e33f CMP EAX,0x102 */
        uint32_t a_ = c->r[0], b_ = 0x102u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e344u; recomp_jump(c, 0x42e354u); return; }  /* 0042e344 JE 0x42e354 */
    c->eip = 0x42e344u; recomp_jump(c, 0x42e346u); return;
}
__attribute__((noinline)) void fn_0042e346(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0042e346 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0042e34a ADD EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    {   /* 0042e34d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e34e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42e354u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e34eu; recomp_jump(c, 0x42e354u); return;
}
__attribute__((noinline)) void fn_0042e354(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0042e354 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0042e357 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e359 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e35a CALL dword ptr [0x9eb0b8] */
        uint32_t t_ = rd32(0x9eb0b8u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e360u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e35au; recomp_jump(c, 0x42e360u); return;
}
__attribute__((noinline)) void fn_0042e360(X86 *RECOMP_CTX c) {
    {   /* 0042e360 CMP EAX,0x102 */
        uint32_t a_ = c->r[0], b_ = 0x102u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e365u; recomp_jump(c, 0x42e36eu); return; }  /* 0042e365 JE 0x42e36e */
    c->eip = 0x42e365u; recomp_jump(c, 0x42e367u); return;
}
__attribute__((noinline)) void fn_0042e367(X86 *RECOMP_CTX c) {
    {   /* 0042e367 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e368 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42e36eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e368u; recomp_jump(c, 0x42e36eu); return;
}
__attribute__((noinline)) void fn_0042e36e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0042e36e MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[2] + 0x1cu));  /* 0042e372 MOV ECX,dword ptr [EDX + 0x1c] */
    c->r[0] = rd32(c->r[1]);  /* 0042e375 MOV EAX,dword ptr [ECX] */
    {   /* 0042e377 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x42e37au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e377u; recomp_jump(c, 0x42e37au); return;
}
__attribute__((noinline)) void fn_0042e37a(X86 *RECOMP_CTX c) {
    {   /* 0042e37a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e37b CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x42e37du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e37bu; recomp_jump(c, 0x42e37du); return;
}
__attribute__((noinline)) void fn_0042e37d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0042e37d MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0042e380 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e382 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e384 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e385 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x42e387u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e385u; recomp_jump(c, 0x42e387u); return;
}
__attribute__((noinline)) void fn_0042e387(X86 *RECOMP_CTX c) {
    {   /* 0042e387 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e388 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x42e38au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e388u; recomp_jump(c, 0x42e38au); return;
}
__attribute__((noinline)) void fn_0042e38a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0042e38a MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0042e38d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e38f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e391 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e392 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x42e394u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e392u; recomp_jump(c, 0x42e394u); return;
}
__attribute__((noinline)) void fn_0042e394(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0042e394 MOV EAX,dword ptr [ESP + 0x14] */
    c->eip = 0x42e398u; recomp_jump(c, 0x42e330u); return;  /* 0042e398 JMP 0x42e330 */
}
__attribute__((noinline)) void fn_0042e3a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0042e3a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0042e3a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e3a8 PUSH 0x975c7b */
        uint32_t v_ = 0x975c7bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e3ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0042e3ae MOV AL,byte ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0042e3b2 MOV dword ptr FS:[0x0],ESP */
    {   /* 0042e3b9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e3ba XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042e3bc CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042e3be PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e3bf MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9f213cu));  /* 0042e3c1 MOV dword ptr [ESI],0x9f213c */
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[3]));  /* 0042e3c7 MOV byte ptr [ESI + 0x4],BL */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0042e3ca MOV dword ptr [ESI + 0x8],EBX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0042e3cd MOV dword ptr [ESI + 0xc],EBX */
    if (c->eflags_zf) { c->eip = 0x42e3d0u; recomp_jump(c, 0x42e427u); return; }  /* 0042e3d0 JE 0x42e427 */
    c->eip = 0x42e3d0u; recomp_jump(c, 0x42e3d2u); return;
}
__attribute__((noinline)) void fn_0042e3d2(X86 *RECOMP_CTX c) {
    {   /* 0042e3d2 PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e3d4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e3d9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x42e3d4u; recomp_jump(c, 0x42e3d9u); return;
}
__attribute__((noinline)) void fn_0042e3d9(X86 *RECOMP_CTX c) {
    {   /* 0042e3d9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0042e3dc MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0042e3e0 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0042e3e2 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x42e3e6u; recomp_jump(c, 0x42e406u); return; }  /* 0042e3e6 JE 0x42e406 */
    c->eip = 0x42e3e6u; recomp_jump(c, 0x42e3e8u); return;
}
__attribute__((noinline)) void fn_0042e3e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0042e3e8 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0042e3ec MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0042e3f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0042e3f1 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0042e3f5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0042e3f6 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0042e3fa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e3fb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e3fc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0042e3fd MOV ECX,EAX */
    {   /* 0042e3ff CALL 0x42e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e404u);
        recomp_call(c, 0x42e250u);
    }
    c->eip = 0x42e3ffu; recomp_jump(c, 0x42e404u); return;
}
__attribute__((noinline)) void fn_0042e404(X86 *RECOMP_CTX c) {
    c->eip = 0x42e404u; recomp_jump(c, 0x42e408u); return;  /* 0042e404 JMP 0x42e408 */
}
__attribute__((noinline)) void fn_0042e406(X86 *RECOMP_CTX c) {
    {   /* 0042e406 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42e406u; recomp_jump(c, 0x42e408u); return;
}
__attribute__((noinline)) void fn_0042e408(X86 *RECOMP_CTX c) {
    {   /* 0042e408 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0042e40a MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0042e412 MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x42e415u; recomp_jump(c, 0x42e427u); return; }  /* 0042e415 JNE 0x42e427 */
    c->eip = 0x42e415u; recomp_jump(c, 0x42e417u); return;
}
__attribute__((noinline)) void fn_0042e417(X86 *RECOMP_CTX c) {
    {   /* 0042e417 PUSH 0x48 */
        uint32_t v_ = 0x48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e419 PUSH 0x9f2104 */
        uint32_t v_ = 0x9f2104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e41e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e41f CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e424u);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x42e41fu; recomp_jump(c, 0x42e424u); return;
}
__attribute__((noinline)) void fn_0042e424(X86 *RECOMP_CTX c) {
    {   /* 0042e424 ADD ESP,0xc */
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
    c->eip = 0x42e424u; recomp_jump(c, 0x42e427u); return;
}
__attribute__((noinline)) void fn_0042e427(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0042e427 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0042e42b MOV EAX,ESI */
    {   /* 0042e42d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042e42e MOV dword ptr FS:[0x0],ECX */
    {   /* 0042e435 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042e436 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0042e439 RET 0x14 */
}
__attribute__((noinline)) void fn_0042e440(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0042e440 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0042e443 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e445u; recomp_jump(c, 0x42e44fu); return; }  /* 0042e445 JE 0x42e44f */
    c->eip = 0x42e445u; recomp_jump(c, 0x42e447u); return;
}
__attribute__((noinline)) void fn_0042e447(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0042e447 MOV ECX,dword ptr [EAX + 0x4] */
    c->eip = 0x42e44au; recomp_jump(c, 0x401010u); return;  /* 0042e44a JMP 0x401010 */
}
__attribute__((noinline)) void fn_0042e44f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042e44f RET 0x4 */
}
__attribute__((noinline)) void fn_0042e460(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0042e460 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0042e463 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e465u; recomp_jump(c, 0x42e46fu); return; }  /* 0042e465 JE 0x42e46f */
    c->eip = 0x42e465u; recomp_jump(c, 0x42e467u); return;
}
__attribute__((noinline)) void fn_0042e467(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0042e467 MOV ECX,dword ptr [EAX + 0x4] */
    c->eip = 0x42e46au; recomp_jump(c, 0x401020u); return;  /* 0042e46a JMP 0x401020 */
}
__attribute__((noinline)) void fn_0042e46f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e46f RET */
}
__attribute__((noinline)) void fn_0042e470(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0042e470 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0042e473 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e475u; recomp_jump(c, 0x42e496u); return; }  /* 0042e475 JE 0x42e496 */
    c->eip = 0x42e475u; recomp_jump(c, 0x42e477u); return;
}
__attribute__((noinline)) void fn_0042e477(X86 *RECOMP_CTX c) {
    {   /* 0042e477 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x2cu);  /* 0042e478 LEA ESI,dword ptr [EAX + 0x2c] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0042e47b MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0042e47e PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e480 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e481 CALL dword ptr [0x9eb0b8] */
        uint32_t t_ = rd32(0x9eb0b8u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e487u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e481u; recomp_jump(c, 0x42e487u); return;
}
__attribute__((noinline)) void fn_0042e487(X86 *RECOMP_CTX c) {
    {   /* 0042e487 CMP EAX,0x102 */
        uint32_t a_ = c->r[0], b_ = 0x102u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e48cu; recomp_jump(c, 0x42e495u); return; }  /* 0042e48c JE 0x42e495 */
    c->eip = 0x42e48cu; recomp_jump(c, 0x42e48eu); return;
}
__attribute__((noinline)) void fn_0042e48e(X86 *RECOMP_CTX c) {
    {   /* 0042e48e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e48f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42e495u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e48fu; recomp_jump(c, 0x42e495u); return;
}
__attribute__((noinline)) void fn_0042e495(X86 *RECOMP_CTX c) {
    {   /* 0042e495 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x42e495u; recomp_jump(c, 0x42e496u); return;
}
__attribute__((noinline)) void fn_0042e496(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e496 RET */
}
__attribute__((noinline)) void fn_0042e4a0(X86 *RECOMP_CTX c) {
    {   /* 0042e4a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e4a1 MOV ESI,ECX */
    {   /* 0042e4a3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e4a5u; recomp_jump(c, 0x42e4adu); return; }  /* 0042e4a5 JNE 0x42e4ad */
    c->eip = 0x42e4a5u; recomp_jump(c, 0x42e4a7u); return;
}
__attribute__((noinline)) void fn_0042e4a7(X86 *RECOMP_CTX c) {
    {   /* 0042e4a7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042e4a9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042e4aa RET 0x4 */
}
__attribute__((noinline)) void fn_0042e4ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e4ad MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0042e4b0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e4b2u; recomp_jump(c, 0x42e509u); return; }  /* 0042e4b2 JE 0x42e509 */
    c->eip = 0x42e4b2u; recomp_jump(c, 0x42e4b4u); return;
}
__attribute__((noinline)) void fn_0042e4b4(X86 *RECOMP_CTX c) {
    {   /* 0042e4b4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0042e4b5 MOV BL,byte ptr [ESP + 0xc] */
    {   /* 0042e4b9 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e4bbu; recomp_jump(c, 0x42e4cau); return; }  /* 0042e4bb JE 0x42e4ca */
    c->eip = 0x42e4bbu; recomp_jump(c, 0x42e4bdu); return;
}
__attribute__((noinline)) void fn_0042e4bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0042e4bd MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0042e4c0 PUSH 0x9eb3f8 */
        uint32_t v_ = 0x9eb3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e4c5 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e4cau);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x42e4c5u; recomp_jump(c, 0x42e4cau); return;
}
__attribute__((noinline)) void fn_0042e4ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0042e4ca MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0042e4cd CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x42e4d0u; recomp_jump(c, 0x42e4d7u); return; }  /* 0042e4d0 JE 0x42e4d7 */
    c->eip = 0x42e4d0u; recomp_jump(c, 0x42e4d2u); return;
}
__attribute__((noinline)) void fn_0042e4d2(X86 *RECOMP_CTX c) {
    {   /* 0042e4d2 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x42e4d5u; recomp_jump(c, 0x42e4f9u); return; }  /* 0042e4d5 JNE 0x42e4f9 */
    c->eip = 0x42e4d5u; recomp_jump(c, 0x42e4d7u); return;
}
__attribute__((noinline)) void fn_0042e4d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e4d7 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x2cu));  /* 0042e4da MOV ECX,dword ptr [EAX + 0x2c] */
    {   /* 0042e4dd ADD EAX,0x2c */
        uint32_t a_ = c->r[0], b_ = 0x2cu;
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
    {   /* 0042e4e0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x42e4e2u; recomp_jump(c, 0x42e4f9u); return; }  /* 0042e4e2 JLE 0x42e4f9 */
    c->eip = 0x42e4e2u; recomp_jump(c, 0x42e4e4u); return;
}
__attribute__((noinline)) void fn_0042e4e4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0042e4e4 MOV ECX,ESI */
    {   /* 0042e4e6 CALL 0x42e470 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e4ebu);
        recomp_call(c, 0x42e470u);
    }
    c->eip = 0x42e4e6u; recomp_jump(c, 0x42e4ebu); return;
}
__attribute__((noinline)) void fn_0042e4eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042e4eb MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0042e4ed MOV ECX,ESI */
    {   /* 0042e4ef CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x42e4f2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e4efu; recomp_jump(c, 0x42e4f2u); return;
}
__attribute__((noinline)) void fn_0042e4f2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0042e4f2 MOV dword ptr [ESI + 0x8],0x0 */
    c->eip = 0x42e4f2u; recomp_jump(c, 0x42e4f9u); return;
}
__attribute__((noinline)) void fn_0042e4f9(X86 *RECOMP_CTX c) {
    {   /* 0042e4f9 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042e4fb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x42e4fcu; recomp_jump(c, 0x42e509u); return; }  /* 0042e4fc JE 0x42e509 */
    c->eip = 0x42e4fcu; recomp_jump(c, 0x42e4feu); return;
}
__attribute__((noinline)) void fn_0042e4fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042e4fe MOV ECX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0042e501 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0042e504 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e509u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x42e504u; recomp_jump(c, 0x42e509u); return;
}
__attribute__((noinline)) void fn_0042e509(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0042e509 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0042e50c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042e50d RET 0x4 */
}
__attribute__((noinline)) void fn_0042e510(X86 *RECOMP_CTX c) {
    {   /* 0042e510 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e511 MOV ESI,ECX */
    {   /* 0042e513 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e515u; recomp_jump(c, 0x42e585u); return; }  /* 0042e515 JE 0x42e585 */
    c->eip = 0x42e515u; recomp_jump(c, 0x42e517u); return;
}
__attribute__((noinline)) void fn_0042e517(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e517 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0042e51a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e51cu; recomp_jump(c, 0x42e585u); return; }  /* 0042e51c JE 0x42e585 */
    c->eip = 0x42e51cu; recomp_jump(c, 0x42e51eu); return;
}
__attribute__((noinline)) void fn_0042e51e(X86 *RECOMP_CTX c) {
    {   /* 0042e51e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0042e51f MOV BL,byte ptr [ESP + 0xc] */
    {   /* 0042e523 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e525u; recomp_jump(c, 0x42e534u); return; }  /* 0042e525 JE 0x42e534 */
    c->eip = 0x42e525u; recomp_jump(c, 0x42e527u); return;
}
__attribute__((noinline)) void fn_0042e527(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0042e527 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0042e52a PUSH 0x9eb3f8 */
        uint32_t v_ = 0x9eb3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e52f CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e534u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x42e52fu; recomp_jump(c, 0x42e534u); return;
}
__attribute__((noinline)) void fn_0042e534(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0042e534 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0042e537 CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x42e53au; recomp_jump(c, 0x42e541u); return; }  /* 0042e53a JE 0x42e541 */
    c->eip = 0x42e53au; recomp_jump(c, 0x42e53cu); return;
}
__attribute__((noinline)) void fn_0042e53c(X86 *RECOMP_CTX c) {
    {   /* 0042e53c CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x42e53fu; recomp_jump(c, 0x42e575u); return; }  /* 0042e53f JNE 0x42e575 */
    c->eip = 0x42e53fu; recomp_jump(c, 0x42e541u); return;
}
__attribute__((noinline)) void fn_0042e541(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e541 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0042e544 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e546u; recomp_jump(c, 0x42e567u); return; }  /* 0042e546 JE 0x42e567 */
    c->eip = 0x42e546u; recomp_jump(c, 0x42e548u); return;
}
__attribute__((noinline)) void fn_0042e548(X86 *RECOMP_CTX c) {
    {   /* 0042e548 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x2cu);  /* 0042e549 LEA EDI,dword ptr [EAX + 0x2c] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0042e54c MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0042e54f PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e551 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e552 CALL dword ptr [0x9eb0b8] */
        uint32_t t_ = rd32(0x9eb0b8u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e558u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e552u; recomp_jump(c, 0x42e558u); return;
}
__attribute__((noinline)) void fn_0042e558(X86 *RECOMP_CTX c) {
    {   /* 0042e558 CMP EAX,0x102 */
        uint32_t a_ = c->r[0], b_ = 0x102u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e55du; recomp_jump(c, 0x42e566u); return; }  /* 0042e55d JE 0x42e566 */
    c->eip = 0x42e55du; recomp_jump(c, 0x42e55fu); return;
}
__attribute__((noinline)) void fn_0042e55f(X86 *RECOMP_CTX c) {
    {   /* 0042e55f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e560 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42e566u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e560u; recomp_jump(c, 0x42e566u); return;
}
__attribute__((noinline)) void fn_0042e566(X86 *RECOMP_CTX c) {
    {   /* 0042e566 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x42e566u; recomp_jump(c, 0x42e567u); return;
}
__attribute__((noinline)) void fn_0042e567(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0042e567 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0042e569 MOV ECX,ESI */
    {   /* 0042e56b CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x42e56eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e56bu; recomp_jump(c, 0x42e56eu); return;
}
__attribute__((noinline)) void fn_0042e56e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0042e56e MOV dword ptr [ESI + 0x8],0x0 */
    c->eip = 0x42e56eu; recomp_jump(c, 0x42e575u); return;
}
__attribute__((noinline)) void fn_0042e575(X86 *RECOMP_CTX c) {
    {   /* 0042e575 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042e577 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x42e578u; recomp_jump(c, 0x42e585u); return; }  /* 0042e578 JE 0x42e585 */
    c->eip = 0x42e578u; recomp_jump(c, 0x42e57au); return;
}
__attribute__((noinline)) void fn_0042e57a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e57a MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0042e57d MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0042e580 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e585u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x42e580u; recomp_jump(c, 0x42e585u); return;
}
__attribute__((noinline)) void fn_0042e585(X86 *RECOMP_CTX c) {
    {   /* 0042e585 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042e586 RET 0x4 */
}
__attribute__((noinline)) void fn_0042e590(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0042e590 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0042e593 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e595u; recomp_jump(c, 0x42e59eu); return; }  /* 0042e595 JNE 0x42e59e */
    c->eip = 0x42e595u; recomp_jump(c, 0x42e597u); return;
}
__attribute__((noinline)) void fn_0042e597(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x8u), (uint32_t)(0x1u));  /* 0042e597 MOV dword ptr [ECX + 0x8],0x1 */
    c->eip = 0x42e597u; recomp_jump(c, 0x42e59eu); return;
}
__attribute__((noinline)) void fn_0042e59e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 0042e59e MOV ECX,dword ptr [ECX + 0xc] */
    {   /* 0042e5a1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e5a3u; recomp_jump(c, 0x42e5bfu); return; }  /* 0042e5a3 JE 0x42e5bf */
    c->eip = 0x42e5a3u; recomp_jump(c, 0x42e5a5u); return;
}
__attribute__((noinline)) void fn_0042e5a5(X86 *RECOMP_CTX c) {
    {   /* 0042e5a5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x20u);  /* 0042e5a6 LEA ESI,dword ptr [ECX + 0x20] */
    {   /* 0042e5a9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e5aa CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e5b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e5aau; recomp_jump(c, 0x42e5b0u); return;
}
__attribute__((noinline)) void fn_0042e5b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0042e5b0 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0042e5b3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e5b5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e5b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e5b8 CALL dword ptr [0x9eb0b4] */
        uint32_t t_ = rd32(0x9eb0b4u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e5beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e5b8u; recomp_jump(c, 0x42e5beu); return;
}
__attribute__((noinline)) void fn_0042e5be(X86 *RECOMP_CTX c) {
    {   /* 0042e5be POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x42e5beu; recomp_jump(c, 0x42e5bfu); return;
}
__attribute__((noinline)) void fn_0042e5bf(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e5bf RET */
}
__attribute__((noinline)) void fn_0042e5c0(X86 *RECOMP_CTX c) {
    {   /* 0042e5c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e5c1 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0042e5c3 MOV AL,byte ptr [ESI + 0x4] */
    {   /* 0042e5c6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e5c8u; recomp_jump(c, 0x42e5fcu); return; }  /* 0042e5c8 JNE 0x42e5fc */
    c->eip = 0x42e5c8u; recomp_jump(c, 0x42e5cau); return;
}
__attribute__((noinline)) void fn_0042e5ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042e5ca MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0042e5cd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e5cfu; recomp_jump(c, 0x42e5fcu); return; }  /* 0042e5cf JE 0x42e5fc */
    c->eip = 0x42e5cfu; recomp_jump(c, 0x42e5d1u); return;
}
__attribute__((noinline)) void fn_0042e5d1(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x4u), (uint8_t)(0x1u));  /* 0042e5d1 MOV byte ptr [ESI + 0x4],0x1 */
    {   /* 0042e5d5 CALL 0x475db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e5dau);
        recomp_call(c, 0x475db0u);
    }
    c->eip = 0x42e5d5u; recomp_jump(c, 0x42e5dau); return;
}
__attribute__((noinline)) void fn_0042e5da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0042e5da MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042e5de MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0042e5e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e5e2 CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e5e7u);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x42e5e2u; recomp_jump(c, 0x42e5e7u); return;
}
__attribute__((noinline)) void fn_0042e5e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0042e5e7 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0042e5eb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042e5ec MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0042e5ef CALL 0x475d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e5f4u);
        recomp_call(c, 0x475d90u);
    }
    c->eip = 0x42e5efu; recomp_jump(c, 0x42e5f4u); return;
}
__attribute__((noinline)) void fn_0042e5f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042e5f4 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0042e5f7 CALL 0x475d40 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e5fcu);
        recomp_call(c, 0x475d40u);
    }
    c->eip = 0x42e5f7u; recomp_jump(c, 0x42e5fcu); return;
}
__attribute__((noinline)) void fn_0042e5fc(X86 *RECOMP_CTX c) {
    {   /* 0042e5fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042e5fd RET 0x8 */
}
__attribute__((noinline)) void fn_0042e600(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0042e600 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0042e603 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e605u; recomp_jump(c, 0x42e60bu); return; }  /* 0042e605 JE 0x42e60b */
    c->eip = 0x42e605u; recomp_jump(c, 0x42e607u); return;
}
__attribute__((noinline)) void fn_0042e607(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0042e607 MOV EAX,dword ptr [EAX + 0x10] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e60a RET */
}
__attribute__((noinline)) void fn_0042e60b(X86 *RECOMP_CTX c) {
    {   /* 0042e60b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e60d RET */
}
__attribute__((noinline)) void fn_0042e610(X86 *RECOMP_CTX c) {
    {   /* 0042e610 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e611 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e613 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0042e616 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e618u; recomp_jump(c, 0x42e689u); return; }  /* 0042e618 JE 0x42e689 */
    c->eip = 0x42e618u; recomp_jump(c, 0x42e61au); return;
}
__attribute__((noinline)) void fn_0042e61a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 0042e61a MOV CL,byte ptr [ESP + 0x8] */
    {   /* 0042e61e TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0042e620 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0042e623 PUSH 0x9eb3f8 */
        uint32_t v_ = 0x9eb3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x42e628u; recomp_jump(c, 0x42e64bu); return; }  /* 0042e628 JE 0x42e64b */
    c->eip = 0x42e628u; recomp_jump(c, 0x42e62au); return;
}
__attribute__((noinline)) void fn_0042e62a(X86 *RECOMP_CTX c) {
    {   /* 0042e62a CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e62fu);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x42e62au; recomp_jump(c, 0x42e62fu); return;
}
__attribute__((noinline)) void fn_0042e62f(X86 *RECOMP_CTX c) {
    {   /* 0042e62f CMP dword ptr [ESI + 0x8],0x1 */
        uint32_t ad_ = (c->r[6] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e633u; recomp_jump(c, 0x42e67au); return; }  /* 0042e633 JNE 0x42e67a */
    c->eip = 0x42e633u; recomp_jump(c, 0x42e635u); return;
}
__attribute__((noinline)) void fn_0042e635(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042e635 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0042e638 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e63a ADD ECX,0x38 */
        uint32_t a_ = c->r[1], b_ = 0x38u;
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
    wr32((c->r[6] + 0x8u), (uint32_t)(0x3u));  /* 0042e63d MOV dword ptr [ESI + 0x8],0x3 */
    {   /* 0042e644 CALL 0x404350 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e649u);
        recomp_call(c, 0x404350u);
    }
    c->eip = 0x42e644u; recomp_jump(c, 0x42e649u); return;
}
__attribute__((noinline)) void fn_0042e649(X86 *RECOMP_CTX c) {
    c->eip = 0x42e649u; recomp_jump(c, 0x42e67au); return;  /* 0042e649 JMP 0x42e67a */
}
__attribute__((noinline)) void fn_0042e64b(X86 *RECOMP_CTX c) {
    {   /* 0042e64b CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e650u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x42e64bu; recomp_jump(c, 0x42e650u); return;
}
__attribute__((noinline)) void fn_0042e650(X86 *RECOMP_CTX c) {
    {   /* 0042e650 CMP dword ptr [ESI + 0x8],0x3 */
        uint32_t ad_ = (c->r[6] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e654u; recomp_jump(c, 0x42e67au); return; }  /* 0042e654 JNE 0x42e67a */
    c->eip = 0x42e654u; recomp_jump(c, 0x42e656u); return;
}
__attribute__((noinline)) void fn_0042e656(X86 *RECOMP_CTX c) {
    {   /* 0042e656 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 0042e657 MOV EDI,dword ptr [ESI + 0xc] */
    {   /* 0042e65a ADD EDI,0x38 */
        uint32_t a_ = c->r[7], b_ = 0x38u;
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
    {   /* 0042e65d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(0x1u));  /* 0042e65e MOV dword ptr [ESI + 0x8],0x1 */
    {   /* 0042e665 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e66bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e665u; recomp_jump(c, 0x42e66bu); return;
}
__attribute__((noinline)) void fn_0042e66b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0042e66b MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0042e66e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e670 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e672 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e673 CALL dword ptr [0x9eb0b4] */
        uint32_t t_ = rd32(0x9eb0b4u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e679u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e673u; recomp_jump(c, 0x42e679u); return;
}
__attribute__((noinline)) void fn_0042e679(X86 *RECOMP_CTX c) {
    {   /* 0042e679 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x42e679u; recomp_jump(c, 0x42e67au); return;
}
__attribute__((noinline)) void fn_0042e67a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 0042e67a MOV ESI,dword ptr [ESI + 0xc] */
    {   /* 0042e67d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e67fu; recomp_jump(c, 0x42e689u); return; }  /* 0042e67f JE 0x42e689 */
    c->eip = 0x42e67fu; recomp_jump(c, 0x42e681u); return;
}
__attribute__((noinline)) void fn_0042e681(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0042e681 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0042e684 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e689u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x42e684u; recomp_jump(c, 0x42e689u); return;
}
__attribute__((noinline)) void fn_0042e689(X86 *RECOMP_CTX c) {
    {   /* 0042e689 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042e68a RET 0x4 */
}
__attribute__((noinline)) void fn_0042e690(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0042e690 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 0042e693 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042e695 CMP EDX,0x3 */
        uint32_t a_ = c->r[2], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042e698 SETE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e69b RET */
}
__attribute__((noinline)) void fn_0042e6a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0042e6a0 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0042e6a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e6a5u; recomp_jump(c, 0x42e6abu); return; }  /* 0042e6a5 JE 0x42e6ab */
    c->eip = 0x42e6a5u; recomp_jump(c, 0x42e6a7u); return;
}
__attribute__((noinline)) void fn_0042e6a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x2cu));  /* 0042e6a7 MOV EAX,dword ptr [EAX + 0x2c] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e6aa RET */
}
__attribute__((noinline)) void fn_0042e6ab(X86 *RECOMP_CTX c) {
    {   /* 0042e6ab XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e6ad RET */
}
__attribute__((noinline)) void fn_0042e6b0(X86 *RECOMP_CTX c) {
    {   /* 0042e6b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e6b1 MOV ESI,ECX */
    {   /* 0042e6b3 CALL 0x42e2d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e6b8u);
        recomp_call(c, 0x42e2d0u);
    }
    c->eip = 0x42e6b3u; recomp_jump(c, 0x42e6b8u); return;
}
__attribute__((noinline)) void fn_0042e6b8(X86 *RECOMP_CTX c) {
    {   /* 0042e6b8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e6bdu; recomp_jump(c, 0x42e6c8u); return; }  /* 0042e6bd JE 0x42e6c8 */
    c->eip = 0x42e6bdu; recomp_jump(c, 0x42e6bfu); return;
}
__attribute__((noinline)) void fn_0042e6bf(X86 *RECOMP_CTX c) {
    {   /* 0042e6bf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e6c0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e6c5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42e6c0u; recomp_jump(c, 0x42e6c5u); return;
}
__attribute__((noinline)) void fn_0042e6c5(X86 *RECOMP_CTX c) {
    {   /* 0042e6c5 ADD ESP,0x4 */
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
    c->eip = 0x42e6c5u; recomp_jump(c, 0x42e6c8u); return;
}
__attribute__((noinline)) void fn_0042e6c8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0042e6c8 MOV EAX,ESI */
    {   /* 0042e6ca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042e6cb RET 0x4 */
}
__attribute__((noinline)) void fn_0042e6d0(X86 *RECOMP_CTX c) {
    {   /* 0042e6d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e6d1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e6d3 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0042e6d6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0x9f213cu));  /* 0042e6d8 MOV dword ptr [ESI],0x9f213c */
    if (c->eflags_zf) { c->eip = 0x42e6deu; recomp_jump(c, 0x42e6edu); return; }  /* 0042e6de JE 0x42e6ed */
    c->eip = 0x42e6deu; recomp_jump(c, 0x42e6e0u); return;
}
__attribute__((noinline)) void fn_0042e6e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0042e6e0 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0042e6e3 PUSH 0x9eb3f8 */
        uint32_t v_ = 0x9eb3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e6e8 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e6edu);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x42e6e8u; recomp_jump(c, 0x42e6edu); return;
}
__attribute__((noinline)) void fn_0042e6ed(X86 *RECOMP_CTX c) {
    {   /* 0042e6ed CMP dword ptr [ESI + 0x8],0x1 */
        uint32_t ad_ = (c->r[6] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e6f1u; recomp_jump(c, 0x42e6fau); return; }  /* 0042e6f1 JNE 0x42e6fa */
    c->eip = 0x42e6f1u; recomp_jump(c, 0x42e6f3u); return;
}
__attribute__((noinline)) void fn_0042e6f3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(0x2u));  /* 0042e6f3 MOV dword ptr [ESI + 0x8],0x2 */
    c->eip = 0x42e6f3u; recomp_jump(c, 0x42e6fau); return;
}
__attribute__((noinline)) void fn_0042e6fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e6fa MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0042e6fd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e6ffu; recomp_jump(c, 0x42e709u); return; }  /* 0042e6ff JE 0x42e709 */
    c->eip = 0x42e6ffu; recomp_jump(c, 0x42e701u); return;
}
__attribute__((noinline)) void fn_0042e701(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0042e701 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0042e704 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e709u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x42e704u; recomp_jump(c, 0x42e709u); return;
}
__attribute__((noinline)) void fn_0042e709(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e709 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0042e70c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e70eu; recomp_jump(c, 0x42e770u); return; }  /* 0042e70e JE 0x42e770 */
    c->eip = 0x42e70eu; recomp_jump(c, 0x42e710u); return;
}
__attribute__((noinline)) void fn_0042e710(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0042e710 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0042e713 PUSH 0x9eb3f8 */
        uint32_t v_ = 0x9eb3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e718 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e71du);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x42e718u; recomp_jump(c, 0x42e71du); return;
}
__attribute__((noinline)) void fn_0042e71d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0042e71d MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0042e720 CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x42e723u; recomp_jump(c, 0x42e72au); return; }  /* 0042e723 JE 0x42e72a */
    c->eip = 0x42e723u; recomp_jump(c, 0x42e725u); return;
}
__attribute__((noinline)) void fn_0042e725(X86 *RECOMP_CTX c) {
    {   /* 0042e725 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x42e728u; recomp_jump(c, 0x42e765u); return; }  /* 0042e728 JNE 0x42e765 */
    c->eip = 0x42e728u; recomp_jump(c, 0x42e72au); return;
}
__attribute__((noinline)) void fn_0042e72a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e72a MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0042e72d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e72fu; recomp_jump(c, 0x42e750u); return; }  /* 0042e72f JE 0x42e750 */
    c->eip = 0x42e72fu; recomp_jump(c, 0x42e731u); return;
}
__attribute__((noinline)) void fn_0042e731(X86 *RECOMP_CTX c) {
    {   /* 0042e731 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x2cu);  /* 0042e732 LEA EDI,dword ptr [EAX + 0x2c] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0042e735 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0042e738 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e73a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e73b CALL dword ptr [0x9eb0b8] */
        uint32_t t_ = rd32(0x9eb0b8u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e741u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e73bu; recomp_jump(c, 0x42e741u); return;
}
__attribute__((noinline)) void fn_0042e741(X86 *RECOMP_CTX c) {
    {   /* 0042e741 CMP EAX,0x102 */
        uint32_t a_ = c->r[0], b_ = 0x102u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e746u; recomp_jump(c, 0x42e74fu); return; }  /* 0042e746 JE 0x42e74f */
    c->eip = 0x42e746u; recomp_jump(c, 0x42e748u); return;
}
__attribute__((noinline)) void fn_0042e748(X86 *RECOMP_CTX c) {
    {   /* 0042e748 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e749 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42e74fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e749u; recomp_jump(c, 0x42e74fu); return;
}
__attribute__((noinline)) void fn_0042e74f(X86 *RECOMP_CTX c) {
    {   /* 0042e74f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x42e74fu; recomp_jump(c, 0x42e750u); return;
}
__attribute__((noinline)) void fn_0042e750(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0042e750 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0042e752 MOV ECX,ESI */
    {   /* 0042e754 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x42e757u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e754u; recomp_jump(c, 0x42e757u); return;
}
__attribute__((noinline)) void fn_0042e757(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042e757 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0042e759 MOV ECX,ESI */
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0042e75b MOV dword ptr [ESI + 0x8],0x0 */
    {   /* 0042e762 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x42e765u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e762u; recomp_jump(c, 0x42e765u); return;
}
__attribute__((noinline)) void fn_0042e765(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042e765 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0042e768 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0042e76b CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e770u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x42e76bu; recomp_jump(c, 0x42e770u); return;
}
__attribute__((noinline)) void fn_0042e770(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042e770 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0042e773 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e775u; recomp_jump(c, 0x42e784u); return; }  /* 0042e775 JE 0x42e784 */
    c->eip = 0x42e775u; recomp_jump(c, 0x42e777u); return;
}
__attribute__((noinline)) void fn_0042e777(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0042e777 MOV EDX,dword ptr [ECX] */
    {   /* 0042e779 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e77b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x42e77du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e77bu; recomp_jump(c, 0x42e77du); return;
}
__attribute__((noinline)) void fn_0042e77d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0042e77d MOV dword ptr [ESI + 0xc],0x0 */
    c->eip = 0x42e77du; recomp_jump(c, 0x42e784u); return;
}
__attribute__((noinline)) void fn_0042e784(X86 *RECOMP_CTX c) {
    {   /* 0042e784 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e785 RET */
}
__attribute__((noinline)) void fn_0042e790(X86 *RECOMP_CTX c) {
    {   /* 0042e790 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e791 MOV ESI,ECX */
    {   /* 0042e793 CALL 0x42e6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e798u);
        recomp_call(c, 0x42e6d0u);
    }
    c->eip = 0x42e793u; recomp_jump(c, 0x42e798u); return;
}
__attribute__((noinline)) void fn_0042e798(X86 *RECOMP_CTX c) {
    {   /* 0042e798 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e79du; recomp_jump(c, 0x42e7a8u); return; }  /* 0042e79d JE 0x42e7a8 */
    c->eip = 0x42e79du; recomp_jump(c, 0x42e79fu); return;
}
__attribute__((noinline)) void fn_0042e79f(X86 *RECOMP_CTX c) {
    {   /* 0042e79f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e7a0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e7a5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42e7a0u; recomp_jump(c, 0x42e7a5u); return;
}
__attribute__((noinline)) void fn_0042e7a5(X86 *RECOMP_CTX c) {
    {   /* 0042e7a5 ADD ESP,0x4 */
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
    c->eip = 0x42e7a5u; recomp_jump(c, 0x42e7a8u); return;
}
__attribute__((noinline)) void fn_0042e7a8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0042e7a8 MOV EAX,ESI */
    {   /* 0042e7aa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042e7ab RET 0x4 */
}
__attribute__((noinline)) void fn_0042e7b0(X86 *RECOMP_CTX c) {
    {   /* 0042e7b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e7b1 MOV ESI,ECX */
    {   /* 0042e7b3 CALL 0x70a260 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e7b8u);
        recomp_call(c, 0x70a260u);
    }
    c->eip = 0x42e7b3u; recomp_jump(c, 0x42e7b8u); return;
}
__attribute__((noinline)) void fn_0042e7b8(X86 *RECOMP_CTX c) {
    {   /* 0042e7b8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e7bdu; recomp_jump(c, 0x42e7c8u); return; }  /* 0042e7bd JE 0x42e7c8 */
    c->eip = 0x42e7bdu; recomp_jump(c, 0x42e7bfu); return;
}
__attribute__((noinline)) void fn_0042e7bf(X86 *RECOMP_CTX c) {
    {   /* 0042e7bf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e7c0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e7c5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42e7c0u; recomp_jump(c, 0x42e7c5u); return;
}
__attribute__((noinline)) void fn_0042e7c5(X86 *RECOMP_CTX c) {
    {   /* 0042e7c5 ADD ESP,0x4 */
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
    c->eip = 0x42e7c5u; recomp_jump(c, 0x42e7c8u); return;
}
__attribute__((noinline)) void fn_0042e7c8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0042e7c8 MOV EAX,ESI */
    {   /* 0042e7ca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042e7cb RET 0x4 */
}
__attribute__((noinline)) void fn_0042e7d0(X86 *RECOMP_CTX c) {
    {   /* 0042e7d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e7d1 MOV ESI,ECX */
    {   /* 0042e7d3 CALL 0x70c3c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e7d8u);
        recomp_call(c, 0x70c3c0u);
    }
    c->eip = 0x42e7d3u; recomp_jump(c, 0x42e7d8u); return;
}
__attribute__((noinline)) void fn_0042e7d8(X86 *RECOMP_CTX c) {
    {   /* 0042e7d8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 0042e7da MOV dword ptr [ESI + 0x20],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0042e7dd MOV dword ptr [ESI + 0xc],EAX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0042e7e0 MOV dword ptr [ESI + 0x10],EAX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0042e7e3 MOV dword ptr [ESI + 0x14],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0042e7e6 MOV dword ptr [ESI + 0x18],EAX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0042e7e9 MOV dword ptr [ESI + 0x1c],EAX */
    wr8((c->r[6] + 0x3cu), (uint8_t)((uint8_t)c->r[0]));  /* 0042e7ec MOV byte ptr [ESI + 0x3c],AL */
    wr32((c->r[6] + 0x144u), (uint32_t)(c->r[0]));  /* 0042e7ef MOV dword ptr [ESI + 0x144],EAX */
    wr32((c->r[6] + 0x140u), (uint32_t)(c->r[0]));  /* 0042e7f5 MOV dword ptr [ESI + 0x140],EAX */
    wr32((c->r[6] + 0x148u), (uint32_t)(c->r[0]));  /* 0042e7fb MOV dword ptr [ESI + 0x148],EAX */
    wr32((c->r[6] + 0x14cu), (uint32_t)(c->r[0]));  /* 0042e801 MOV dword ptr [ESI + 0x14c],EAX */
    wr8((c->r[6] + 0x28u), (uint8_t)((uint8_t)c->r[0]));  /* 0042e807 MOV byte ptr [ESI + 0x28],AL */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 0042e80a MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 0042e80d MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0042e810 MOV dword ptr [ESI + 0x38],EAX */
    wr8((c->r[6] + 0x24u), (uint8_t)((uint8_t)c->r[0]));  /* 0042e813 MOV byte ptr [ESI + 0x24],AL */
    wr32(c->r[6], (uint32_t)(0x9f216cu));  /* 0042e816 MOV dword ptr [ESI],0x9f216c */
    wr32((c->r[6] + 0x30u), (uint32_t)(0xffffffffu));  /* 0042e81c MOV dword ptr [ESI + 0x30],0xffffffff */
    c->r[0] = c->r[6];  /* 0042e823 MOV EAX,ESI */
    {   /* 0042e825 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042e826 RET */
}
__attribute__((noinline)) void fn_0042e830(X86 *RECOMP_CTX c) {
    {   /* 0042e830 SUB ESP,0x16c */
        uint32_t a_ = c->r[4], b_ = 0x16cu;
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
    c->r[0] = rd32(0xad3404u);  /* 0042e836 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x168u), (uint32_t)(c->r[0]));  /* 0042e83b MOV dword ptr [ESP + 0x168],EAX */
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 0042e842 MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 0042e845 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e847u; recomp_jump(c, 0x42e87cu); return; }  /* 0042e847 JNE 0x42e87c */
    c->eip = 0x42e847u; recomp_jump(c, 0x42e849u); return;
}
__attribute__((noinline)) void fn_0042e849(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x170u));  /* 0042e849 MOV EAX,dword ptr [ESP + 0x170] */
    {   /* 0042e850 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e851 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e852 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0042e854 MOV EDI,EAX */
    wr32(c->r[7], (uint32_t)(c->r[1]));  /* 0042e856 MOV dword ptr [EDI],ECX */
    c->r[2] = c->r[1];  /* 0042e858 MOV EDX,ECX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[2]));  /* 0042e85a MOV dword ptr [EDI + 0x4],EDX */
    c->r[6] = c->r[1];  /* 0042e85d MOV ESI,ECX */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0042e85f MOV dword ptr [EDI + 0x8],ESI */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[1]));  /* 0042e862 MOV dword ptr [EDI + 0xc],ECX */
    {   /* 0042e865 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042e866 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x168u));  /* 0042e867 MOV ECX,dword ptr [ESP + 0x168] */
    {   /* 0042e86e CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x42e873u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x42e86eu; recomp_jump(c, 0x42e873u); return;
}
__attribute__((noinline)) void fn_0042e873(X86 *RECOMP_CTX c) {
    {   /* 0042e873 ADD ESP,0x16c */
        uint32_t a_ = c->r[4], b_ = 0x16cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042e879 RET 0x4 */
}
__attribute__((noinline)) void fn_0042e87c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x28u);  /* 0042e87c LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0042e880 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e881 ADD ECX,0x3c */
        uint32_t a_ = c->r[1], b_ = 0x3cu;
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
    {   /* 0042e884 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e885 CALL dword ptr [0x9eb12c] */
        uint32_t t_ = rd32(0x9eb12cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42e88bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e885u; recomp_jump(c, 0x42e88bu); return;
}
__attribute__((noinline)) void fn_0042e88b(X86 *RECOMP_CTX c) {
    {   /* 0042e88b CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x42e88eu; recomp_jump(c, 0x42e89fu); return; }  /* 0042e88e JE 0x42e89f */
    c->eip = 0x42e88eu; recomp_jump(c, 0x42e890u); return;
}
__attribute__((noinline)) void fn_0042e890(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0042e890 MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0042e894 MOV EDX,dword ptr [ESP + 0x40] */
    wr32(c->r[4], (uint32_t)(c->r[1]));  /* 0042e898 MOV dword ptr [ESP],ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 0042e89b MOV dword ptr [ESP + 0x4],EDX */
    c->eip = 0x42e89bu; recomp_jump(c, 0x42e89fu); return;
}
__attribute__((noinline)) void fn_0042e89f(X86 *RECOMP_CTX c) {
    {   /* 0042e89f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e8a0 CALL dword ptr [0x9eb120] */
        uint32_t t_ = rd32(0x9eb120u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e8a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e8a0u; recomp_jump(c, 0x42e8a6u); return;
}
__attribute__((noinline)) void fn_0042e8a6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 0042e8a6 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0042e8aa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x4u);  /* 0042e8ab LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0042e8af PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e8b0 CALL dword ptr [0x9eb138] */
        uint32_t t_ = rd32(0x9eb138u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e8b6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e8b0u; recomp_jump(c, 0x42e8b6u); return;
}
__attribute__((noinline)) void fn_0042e8b6(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x8u);  /* 0042e8b6 LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 0042e8ba PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0042e8bb LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0042e8bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e8c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e8c2 CALL dword ptr [0x9eb134] */
        uint32_t t_ = rd32(0x9eb134u);
        c->r[4] -= 4; wr32(c->r[4], 0x42e8c8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e8c2u; recomp_jump(c, 0x42e8c8u); return;
}
__attribute__((noinline)) void fn_0042e8c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x170u));  /* 0042e8c8 MOV EAX,dword ptr [ESP + 0x170] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0042e8cf MOV EDX,dword ptr [ESP + 0x8] */
    c->r[1] = c->r[0];  /* 0042e8d3 MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0042e8d5 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0042e8d7 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0042e8db MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0042e8de MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0042e8e2 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0042e8e5 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 0042e8e9 MOV dword ptr [ECX + 0xc],EDX */
    c->r[1] = rd32((c->r[4] + 0x168u));  /* 0042e8ec MOV ECX,dword ptr [ESP + 0x168] */
    {   /* 0042e8f3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x42e8f8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x42e8f3u; recomp_jump(c, 0x42e8f8u); return;
}
__attribute__((noinline)) void fn_0042e8f8(X86 *RECOMP_CTX c) {
    {   /* 0042e8f8 ADD ESP,0x16c */
        uint32_t a_ = c->r[4], b_ = 0x16cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042e8fe RET 0x4 */
}
__attribute__((noinline)) void fn_0042e910(X86 *RECOMP_CTX c) {
    {   /* 0042e910 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e911 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042e912 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0042e914 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0042e917 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042e919 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x42e91bu; recomp_jump(c, 0x42e924u); return; }  /* 0042e91b JE 0x42e924 */
    c->eip = 0x42e91bu; recomp_jump(c, 0x42e91du); return;
}
__attribute__((noinline)) void fn_0042e91d(X86 *RECOMP_CTX c) {
    {   /* 0042e91d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0042e91e MOV AL,0x1 */
    {   /* 0042e920 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042e921 RET 0x8 */
}
__attribute__((noinline)) void fn_0042e924(X86 *RECOMP_CTX c) {
    {   /* 0042e924 CMP dword ptr [ESI + 0x20],EBP */
        uint32_t ad_ = (c->r[6] + 0x20u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0042e927 MOV AL,byte ptr [ESP + 0x10] */
    {   /* 0042e92b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[5]));  /* 0042e92c MOV dword ptr [ESI + 0x14],EBP */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[5]));  /* 0042e92f MOV dword ptr [ESI + 0x10],EBP */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[5]));  /* 0042e932 MOV dword ptr [ESI + 0x18],EBP */
    if (!c->eflags_zf) { c->eip = 0x42e935u; recomp_jump(c, 0x42e949u); return; }  /* 0042e935 JNE 0x42e949 */
    c->eip = 0x42e935u; recomp_jump(c, 0x42e937u); return;
}
__attribute__((noinline)) void fn_0042e937(X86 *RECOMP_CTX c) {
    {   /* 0042e937 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e939u; recomp_jump(c, 0x42e942u); return; }  /* 0042e939 JE 0x42e942 */
    c->eip = 0x42e939u; recomp_jump(c, 0x42e93bu); return;
}
__attribute__((noinline)) void fn_0042e93b(X86 *RECOMP_CTX c) {
    c->r[3] = 0x9f21c0u;  /* 0042e93b MOV EBX,0x9f21c0 */
    c->eip = 0x42e940u; recomp_jump(c, 0x42e957u); return;  /* 0042e940 JMP 0x42e957 */
}
__attribute__((noinline)) void fn_0042e942(X86 *RECOMP_CTX c) {
    c->r[3] = 0x9f21bcu;  /* 0042e942 MOV EBX,0x9f21bc */
    c->eip = 0x42e947u; recomp_jump(c, 0x42e957u); return;  /* 0042e947 JMP 0x42e957 */
}
__attribute__((noinline)) void fn_0042e949(X86 *RECOMP_CTX c) {
    {   /* 0042e949 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = 0x9f21b8u;  /* 0042e94b MOV EBX,0x9f21b8 */
    if (!c->eflags_zf) { c->eip = 0x42e950u; recomp_jump(c, 0x42e957u); return; }  /* 0042e950 JNE 0x42e957 */
    c->eip = 0x42e950u; recomp_jump(c, 0x42e952u); return;
}
__attribute__((noinline)) void fn_0042e952(X86 *RECOMP_CTX c) {
    c->r[3] = 0x9f21b4u;  /* 0042e952 MOV EBX,0x9f21b4 */
    c->eip = 0x42e952u; recomp_jump(c, 0x42e957u); return;
}
__attribute__((noinline)) void fn_0042e957(X86 *RECOMP_CTX c) {
    {   /* 0042e957 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x3cu);  /* 0042e958 LEA EDI,dword ptr [ESI + 0x3c] */
    {   /* 0042e95b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e95c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e95d CALL 0x960e6c */
        c->r[4] -= 4; wr32(c->r[4], 0x42e962u);
        recomp_call(c, 0x960e6cu);
    }
    c->eip = 0x42e95du; recomp_jump(c, 0x42e962u); return;
}
__attribute__((noinline)) void fn_0042e962(X86 *RECOMP_CTX c) {
    {   /* 0042e962 ADD ESP,0x8 */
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
    {   /* 0042e965 CMP EAX,EBP */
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
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0042e967 MOV dword ptr [ESI + 0x1c],EAX */
    if (!c->eflags_zf) { c->eip = 0x42e96au; recomp_jump(c, 0x42e9abu); return; }  /* 0042e96a JNE 0x42e9ab */
    c->eip = 0x42e96au; recomp_jump(c, 0x42e96cu); return;
}
__attribute__((noinline)) void fn_0042e96c(X86 *RECOMP_CTX c) {
    {   /* 0042e96c CMP dword ptr [ESI + 0x20],0x1 */
        uint32_t ad_ = (c->r[6] + 0x20u);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e970u; recomp_jump(c, 0x42e9abu); return; }  /* 0042e970 JNE 0x42e9ab */
    c->eip = 0x42e970u; recomp_jump(c, 0x42e972u); return;
}
__attribute__((noinline)) void fn_0042e972(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0042e972 MOV AL,byte ptr [ESP + 0x18] */
    {   /* 0042e976 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x9f21b0u;  /* 0042e978 MOV EAX,0x9f21b0 */
    if (!c->eflags_zf) { c->eip = 0x42e97du; recomp_jump(c, 0x42e984u); return; }  /* 0042e97d JNE 0x42e984 */
    c->eip = 0x42e97du; recomp_jump(c, 0x42e97fu); return;
}
__attribute__((noinline)) void fn_0042e97f(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9f21acu;  /* 0042e97f MOV EAX,0x9f21ac */
    c->eip = 0x42e97fu; recomp_jump(c, 0x42e984u); return;
}
__attribute__((noinline)) void fn_0042e984(X86 *RECOMP_CTX c) {
    {   /* 0042e984 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e985 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e986 CALL 0x960e6c */
        c->r[4] -= 4; wr32(c->r[4], 0x42e98bu);
        recomp_call(c, 0x960e6cu);
    }
    c->eip = 0x42e986u; recomp_jump(c, 0x42e98bu); return;
}
__attribute__((noinline)) void fn_0042e98b(X86 *RECOMP_CTX c) {
    {   /* 0042e98b ADD ESP,0x8 */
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
    {   /* 0042e98e CMP EAX,EBP */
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
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0042e990 MOV dword ptr [ESI + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x42e993u; recomp_jump(c, 0x42e99eu); return; }  /* 0042e993 JE 0x42e99e */
    c->eip = 0x42e993u; recomp_jump(c, 0x42e995u); return;
}
__attribute__((noinline)) void fn_0042e995(X86 *RECOMP_CTX c) {
    {   /* 0042e995 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e996 CALL 0x960d39 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e99bu);
        recomp_call(c, 0x960d39u);
    }
    c->eip = 0x42e996u; recomp_jump(c, 0x42e99bu); return;
}
__attribute__((noinline)) void fn_0042e99b(X86 *RECOMP_CTX c) {
    {   /* 0042e99b ADD ESP,0x4 */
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
    c->eip = 0x42e99bu; recomp_jump(c, 0x42e99eu); return;
}
__attribute__((noinline)) void fn_0042e99e(X86 *RECOMP_CTX c) {
    {   /* 0042e99e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e99f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e9a0 CALL 0x960e6c */
        c->r[4] -= 4; wr32(c->r[4], 0x42e9a5u);
        recomp_call(c, 0x960e6cu);
    }
    c->eip = 0x42e9a0u; recomp_jump(c, 0x42e9a5u); return;
}
__attribute__((noinline)) void fn_0042e9a5(X86 *RECOMP_CTX c) {
    {   /* 0042e9a5 ADD ESP,0x8 */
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
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0042e9a8 MOV dword ptr [ESI + 0x1c],EAX */
    c->eip = 0x42e9a8u; recomp_jump(c, 0x42e9abu); return;
}
__attribute__((noinline)) void fn_0042e9ab(X86 *RECOMP_CTX c) {
    {   /* 0042e9ab CMP dword ptr [ESI + 0x1c],EBP */
        uint32_t ad_ = (c->r[6] + 0x1cu);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042e9ae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x42e9afu; recomp_jump(c, 0x42e9ffu); return; }  /* 0042e9af JE 0x42e9ff */
    c->eip = 0x42e9afu; recomp_jump(c, 0x42e9b1u); return;
}
__attribute__((noinline)) void fn_0042e9b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042e9b1 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0042e9b4 CMP EAX,EBP */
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
    wr8((c->r[6] + 0x24u), (uint8_t)(0x1u));  /* 0042e9b6 MOV byte ptr [ESI + 0x24],0x1 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42e9bau; recomp_jump(c, 0x42ea03u); return; }  /* 0042e9ba JBE 0x42ea03 */
    c->eip = 0x42e9bau; recomp_jump(c, 0x42e9bcu); return;
}
__attribute__((noinline)) void fn_0042e9bc(X86 *RECOMP_CTX c) {
    {   /* 0042e9bc CMP dword ptr [ESI + 0x18],EBP */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42e9bfu; recomp_jump(c, 0x42ea03u); return; }  /* 0042e9bf JNE 0x42ea03 */
    c->eip = 0x42e9bfu; recomp_jump(c, 0x42e9c1u); return;
}
__attribute__((noinline)) void fn_0042e9c1(X86 *RECOMP_CTX c) {
    {   /* 0042e9c1 CMP EAX,-0x1 */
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
    c->r[3] = (c->r[3] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042e9c4 SETE BL */
    {   /* 0042e9c7 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e9c9u; recomp_jump(c, 0x42e9d5u); return; }  /* 0042e9c9 JE 0x42e9d5 */
    c->eip = 0x42e9c9u; recomp_jump(c, 0x42e9cbu); return;
}
__attribute__((noinline)) void fn_0042e9cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042e9cb MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0042e9cd MOV ECX,ESI */
    {   /* 0042e9cf CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x42e9d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42e9cfu; recomp_jump(c, 0x42e9d2u); return;
}
__attribute__((noinline)) void fn_0042e9d2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0042e9d2 MOV dword ptr [ESI + 0xc],EAX */
    c->eip = 0x42e9d2u; recomp_jump(c, 0x42e9d5u); return;
}
__attribute__((noinline)) void fn_0042e9d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042e9d5 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0042e9d8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042e9d9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e9deu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x42e9d9u; recomp_jump(c, 0x42e9deu); return;
}
__attribute__((noinline)) void fn_0042e9de(X86 *RECOMP_CTX c) {
    {   /* 0042e9de ADD ESP,0x4 */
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
    {   /* 0042e9e1 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0042e9e3 MOV dword ptr [ESI + 0x18],EAX */
    if (c->eflags_zf) { c->eip = 0x42e9e6u; recomp_jump(c, 0x42ea03u); return; }  /* 0042e9e6 JE 0x42ea03 */
    c->eip = 0x42e9e6u; recomp_jump(c, 0x42e9e8u); return;
}
__attribute__((noinline)) void fn_0042e9e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042e9e8 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0042e9eb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[1]));  /* 0042e9ec MOV dword ptr [ESI + 0x10],ECX */
    {   /* 0042e9ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042e9f0 MOV ECX,ESI */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[5]));  /* 0042e9f2 MOV dword ptr [ESI + 0x14],EBP */
    {   /* 0042e9f5 CALL 0x70a190 */
        c->r[4] -= 4; wr32(c->r[4], 0x42e9fau);
        recomp_call(c, 0x70a190u);
    }
    c->eip = 0x42e9f5u; recomp_jump(c, 0x42e9fau); return;
}
__attribute__((noinline)) void fn_0042e9fa(X86 *RECOMP_CTX c) {
    {   /* 0042e9fa CMP EAX,dword ptr [ESI + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42e9fdu; recomp_jump(c, 0x42ea03u); return; }  /* 0042e9fd JE 0x42ea03 */
    c->eip = 0x42e9fdu; recomp_jump(c, 0x42e9ffu); return;
}
__attribute__((noinline)) void fn_0042e9ff(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x24u), (uint8_t)(0x0u));  /* 0042e9ff MOV byte ptr [ESI + 0x24],0x0 */
    c->eip = 0x42e9ffu; recomp_jump(c, 0x42ea03u); return;
}
__attribute__((noinline)) void fn_0042ea03(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x24u))) & 0xffu);  /* 0042ea03 MOV AL,byte ptr [ESI + 0x24] */
    {   /* 0042ea06 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042ea07 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042ea08 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042ea09 RET 0x8 */
}
__attribute__((noinline)) void fn_0042ea10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xa3b72cu);  /* 0042ea10 MOV EAX,dword ptr [0xa3b72c] */
    {   /* 0042ea15 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0042ea16 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0042ea1a CMP EBX,EAX */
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
    {   /* 0042ea1c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ea1d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042ea1e MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x42ea20u; recomp_jump(c, 0x42ea3fu); return; }  /* 0042ea20 JNE 0x42ea3f */
    c->eip = 0x42ea20u; recomp_jump(c, 0x42ea22u); return;
}
__attribute__((noinline)) void fn_0042ea22(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0042ea22 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0042ea25 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0042ea27 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[7] = c->r[0];  /* 0042ea2b MOV EDI,EAX */
    if (!c->eflags_zf) { c->eip = 0x42ea2du; recomp_jump(c, 0x42ea78u); return; }  /* 0042ea2d JNE 0x42ea78 */
    c->eip = 0x42ea2du; recomp_jump(c, 0x42ea2fu); return;
}
__attribute__((noinline)) void fn_0042ea2f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x148u));  /* 0042ea2f MOV ECX,dword ptr [ESI + 0x148] */
    c->r[3] = rd32(0xa3b730u);  /* 0042ea35 MOV EBX,dword ptr [0xa3b730] */
    {   /* 0042ea3b SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->eip = 0x42ea3du; recomp_jump(c, 0x42ea78u); return;  /* 0042ea3d JMP 0x42ea78 */
}
__attribute__((noinline)) void fn_0042ea3f(X86 *RECOMP_CTX c) {
    {   /* 0042ea3f CMP EBX,dword ptr [0xa3b730] */
        uint32_t a_ = c->r[3], b_ = rd32(0xa3b730u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42ea45u; recomp_jump(c, 0x42ea55u); return; }  /* 0042ea45 JNE 0x42ea55 */
    c->eip = 0x42ea45u; recomp_jump(c, 0x42ea47u); return;
}
__attribute__((noinline)) void fn_0042ea47(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x148u));  /* 0042ea47 MOV EDI,dword ptr [ESI + 0x148] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0042ea4d MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0042ea51 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    c->eip = 0x42ea53u; recomp_jump(c, 0x42ea78u); return;  /* 0042ea53 JMP 0x42ea78 */
}
__attribute__((noinline)) void fn_0042ea55(X86 *RECOMP_CTX c) {
    {   /* 0042ea55 CMP EBX,dword ptr [0xa3b734] */
        uint32_t a_ = c->r[3], b_ = rd32(0xa3b734u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42ea5bu; recomp_jump(c, 0x42ea6eu); return; }  /* 0042ea5b JNE 0x42ea6e */
    c->eip = 0x42ea5bu; recomp_jump(c, 0x42ea5du); return;
}
__attribute__((noinline)) void fn_0042ea5d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042ea5d MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0042ea5f MOV ECX,ESI */
    {   /* 0042ea61 CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x42ea64u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ea61u; recomp_jump(c, 0x42ea64u); return;
}
__attribute__((noinline)) void fn_0042ea64(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0042ea64 MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0042ea66 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0042ea6a SUB EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    c->eip = 0x42ea6cu; recomp_jump(c, 0x42ea78u); return;  /* 0042ea6c JMP 0x42ea78 */
}
__attribute__((noinline)) void fn_0042ea6e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x148u));  /* 0042ea6e MOV EDI,dword ptr [ESI + 0x148] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0042ea74 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x42ea74u; recomp_jump(c, 0x42ea78u); return;
}
__attribute__((noinline)) void fn_0042ea78(X86 *RECOMP_CTX c) {
    {   /* 0042ea78 CMP EDI,dword ptr [ESI + 0x148] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[6] + 0x148u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42ea7eu; recomp_jump(c, 0x42ea8fu); return; }  /* 0042ea7e JE 0x42ea8f */
    c->eip = 0x42ea7eu; recomp_jump(c, 0x42ea80u); return;
}
__attribute__((noinline)) void fn_0042ea80(X86 *RECOMP_CTX c) {
    {   /* 0042ea80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ea81 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042ea82 MOV ECX,ESI */
    {   /* 0042ea84 CALL 0x70a2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ea89u);
        recomp_call(c, 0x70a2a0u);
    }
    c->eip = 0x42ea84u; recomp_jump(c, 0x42ea89u); return;
}
__attribute__((noinline)) void fn_0042ea89(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x148u), (uint32_t)(c->r[7]));  /* 0042ea89 MOV dword ptr [ESI + 0x148],EDI */
    c->eip = 0x42ea89u; recomp_jump(c, 0x42ea8fu); return;
}
__attribute__((noinline)) void fn_0042ea8f(X86 *RECOMP_CTX c) {
    {   /* 0042ea8f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042ea90 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042ea91 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042ea92 RET 0x8 */
}
__attribute__((noinline)) void fn_0042eaa0(X86 *RECOMP_CTX c) {
    {   /* 0042eaa0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042eaa1 MOV ESI,ECX */
    {   /* 0042eaa3 CMP dword ptr [ESI + 0x20],0x1 */
        uint32_t ad_ = (c->r[6] + 0x20u);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x150u), (uint32_t)(0x0u));  /* 0042eaa7 MOV dword ptr [ESI + 0x150],0x0 */
    if (!c->eflags_zf) { c->eip = 0x42eab1u; recomp_jump(c, 0x42eab8u); return; }  /* 0042eab1 JNE 0x42eab8 */
    c->eip = 0x42eab1u; recomp_jump(c, 0x42eab3u); return;
}
__attribute__((noinline)) void fn_0042eab3(X86 *RECOMP_CTX c) {
    {   /* 0042eab3 CALL 0x70a1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42eab8u);
        recomp_call(c, 0x70a1b0u);
    }
    c->eip = 0x42eab3u; recomp_jump(c, 0x42eab8u); return;
}
__attribute__((noinline)) void fn_0042eab8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042eab8 MOV EAX,dword ptr [ESI] */
    {   /* 0042eaba PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eabc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042eabe MOV ECX,ESI */
    {   /* 0042eac0 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x42eac3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42eac0u; recomp_jump(c, 0x42eac3u); return;
}
__attribute__((noinline)) void fn_0042eac3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0042eac3 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0042eac6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42eac8u; recomp_jump(c, 0x42eaffu); return; }  /* 0042eac8 JE 0x42eaff */
    c->eip = 0x42eac8u; recomp_jump(c, 0x42eacau); return;
}
__attribute__((noinline)) void fn_0042eaca(X86 *RECOMP_CTX c) {
    {   /* 0042eaca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eacb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eacc CALL 0x962c0c */
        c->r[4] -= 4; wr32(c->r[4], 0x42ead1u);
        recomp_call(c, 0x962c0cu);
    }
    c->eip = 0x42eaccu; recomp_jump(c, 0x42ead1u); return;
}
__attribute__((noinline)) void fn_0042ead1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 0042ead1 MOV ECX,dword ptr [ESI + 0x1c] */
    {   /* 0042ead4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ead6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ead8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0042ead9 MOV EDI,EAX */
    {   /* 0042eadb CALL 0x962a61 */
        c->r[4] -= 4; wr32(c->r[4], 0x42eae0u);
        recomp_call(c, 0x962a61u);
    }
    c->eip = 0x42eadbu; recomp_jump(c, 0x42eae0u); return;
}
__attribute__((noinline)) void fn_0042eae0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x1cu));  /* 0042eae0 MOV EDX,dword ptr [ESI + 0x1c] */
    {   /* 0042eae3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eae4 CALL 0x962c0c */
        c->r[4] -= 4; wr32(c->r[4], 0x42eae9u);
        recomp_call(c, 0x962c0cu);
    }
    c->eip = 0x42eae4u; recomp_jump(c, 0x42eae9u); return;
}
__attribute__((noinline)) void fn_0042eae9(X86 *RECOMP_CTX c) {
    {   /* 0042eae9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x150u), (uint32_t)(c->r[0]));  /* 0042eaeb MOV dword ptr [ESI + 0x150],EAX */
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0042eaf1 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0042eaf4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eaf5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eaf6 CALL 0x962a61 */
        c->r[4] -= 4; wr32(c->r[4], 0x42eafbu);
        recomp_call(c, 0x962a61u);
    }
    c->eip = 0x42eaf6u; recomp_jump(c, 0x42eafbu); return;
}
__attribute__((noinline)) void fn_0042eafb(X86 *RECOMP_CTX c) {
    {   /* 0042eafb ADD ESP,0x20 */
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
    {   /* 0042eafe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x42eafeu; recomp_jump(c, 0x42eaffu); return;
}
__attribute__((noinline)) void fn_0042eaff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x150u));  /* 0042eaff MOV EAX,dword ptr [ESI + 0x150] */
    {   /* 0042eb05 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042eb06 RET */
}
__attribute__((noinline)) void fn_0042eb10(X86 *RECOMP_CTX c) {
    {   /* 0042eb10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042eb11 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x150u));  /* 0042eb13 MOV EAX,dword ptr [ESI + 0x150] */
    {   /* 0042eb19 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42eb1bu; recomp_jump(c, 0x42eb22u); return; }  /* 0042eb1b JNE 0x42eb22 */
    c->eip = 0x42eb1bu; recomp_jump(c, 0x42eb1du); return;
}
__attribute__((noinline)) void fn_0042eb1d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042eb1d MOV EAX,dword ptr [ESI] */
    {   /* 0042eb1f CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x42eb22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42eb1fu; recomp_jump(c, 0x42eb22u); return;
}
__attribute__((noinline)) void fn_0042eb22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x150u));  /* 0042eb22 MOV EAX,dword ptr [ESI + 0x150] */
    {   /* 0042eb28 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042eb29 RET */
}
__attribute__((noinline)) void fn_0042eb30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0042eb30 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0042eb34 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042eb35 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0042eb37 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0042eb3b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eb3c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042eb3d MOV ECX,ESI */
    {   /* 0042eb3f CALL 0x70a3e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42eb44u);
        recomp_call(c, 0x70a3e0u);
    }
    c->eip = 0x42eb3fu; recomp_jump(c, 0x42eb44u); return;
}
__attribute__((noinline)) void fn_0042eb44(X86 *RECOMP_CTX c) {
    {   /* 0042eb44 ADD dword ptr [ESI + 0x148],EAX */
        uint32_t ad_ = (c->r[6] + 0x148u);
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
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
    {   /* 0042eb4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042eb4b RET 0x8 */
}
__attribute__((noinline)) void fn_0042eb50(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0042eb50 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0042eb54 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0042eb58 MOV EAX,dword ptr [ECX] */
    {   /* 0042eb5a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0042eb5b MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0042eb5f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eb60 CALL dword ptr [EAX + 0x38] */
        uint32_t t_ = rd32((c->r[0] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x42eb63u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42eb60u; recomp_jump(c, 0x42eb63u); return;
}
__attribute__((noinline)) void fn_0042eb63(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042eb63 RET */
}
__attribute__((noinline)) void fn_0042eb70(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0042eb70 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0042eb74 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0042eb78 MOV EAX,dword ptr [ECX] */
    {   /* 0042eb7a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0042eb7b MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0042eb7f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eb80 CALL dword ptr [EAX + 0x3c] */
        uint32_t t_ = rd32((c->r[0] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x42eb83u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42eb80u; recomp_jump(c, 0x42eb83u); return;
}
__attribute__((noinline)) void fn_0042eb83(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042eb83 RET */
}
__attribute__((noinline)) void fn_0042ec40(X86 *RECOMP_CTX c) {
    {   /* 0042ec40 ADD ECX,0x3c */
        uint32_t a_ = c->r[1], b_ = 0x3cu;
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
    {   /* 0042ec43 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ec45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ec46 CALL 0x961409 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ec4bu);
        recomp_call(c, 0x961409u);
    }
    c->eip = 0x42ec46u; recomp_jump(c, 0x42ec4bu); return;
}
__attribute__((noinline)) void fn_0042ec4b(X86 *RECOMP_CTX c) {
    {   /* 0042ec4b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042ec4d ADD ESP,0x8 */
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
    {   /* 0042ec50 CMP EAX,-0x1 */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042ec53 SETNE CL */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 0042ec56 MOV AL,CL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042ec58 RET */
}
__attribute__((noinline)) void fn_0042ec60(X86 *RECOMP_CTX c) {
    {   /* 0042ec60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042ec61 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x24u))) & 0xffu);  /* 0042ec63 MOV AL,byte ptr [ESI + 0x24] */
    {   /* 0042ec66 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42ec68u; recomp_jump(c, 0x42ec82u); return; }  /* 0042ec68 JE 0x42ec82 */
    c->eip = 0x42ec68u; recomp_jump(c, 0x42ec6au); return;
}
__attribute__((noinline)) void fn_0042ec6a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0042ec6a MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0042ec6d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42ec6fu; recomp_jump(c, 0x42ec82u); return; }  /* 0042ec6f JE 0x42ec82 */
    c->eip = 0x42ec6fu; recomp_jump(c, 0x42ec71u); return;
}
__attribute__((noinline)) void fn_0042ec71(X86 *RECOMP_CTX c) {
    {   /* 0042ec71 CALL 0x70a1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ec76u);
        recomp_call(c, 0x70a1b0u);
    }
    c->eip = 0x42ec71u; recomp_jump(c, 0x42ec76u); return;
}
__attribute__((noinline)) void fn_0042ec76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0042ec76 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0042ec79 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ec7a CALL 0x960d39 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ec7fu);
        recomp_call(c, 0x960d39u);
    }
    c->eip = 0x42ec7au; recomp_jump(c, 0x42ec7fu); return;
}
__attribute__((noinline)) void fn_0042ec7f(X86 *RECOMP_CTX c) {
    {   /* 0042ec7f ADD ESP,0x4 */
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
    c->eip = 0x42ec7fu; recomp_jump(c, 0x42ec82u); return;
}
__attribute__((noinline)) void fn_0042ec82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 0042ec82 MOV ECX,dword ptr [ESI + 0x18] */
    {   /* 0042ec85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ec86 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ec8bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42ec86u; recomp_jump(c, 0x42ec8bu); return;
}
__attribute__((noinline)) void fn_0042ec8b(X86 *RECOMP_CTX c) {
    {   /* 0042ec8b ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x18u), (uint32_t)(0x0u));  /* 0042ec8e MOV dword ptr [ESI + 0x18],0x0 */
    wr32((c->r[6] + 0x1cu), (uint32_t)(0x0u));  /* 0042ec95 MOV dword ptr [ESI + 0x1c],0x0 */
    {   /* 0042ec9c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042ec9d RET */
}
__attribute__((noinline)) void fn_0042eca0(X86 *RECOMP_CTX c) {
    {   /* 0042eca0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eca1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042eca2 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042eca4 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0042eca7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0042eca8 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0042ecac CMP EDI,EAX */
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
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0042ecae MOV BL,0x1 */
    if (!c->eflags_zf) { c->eip = 0x42ecb0u; recomp_jump(c, 0x42ecbau); return; }  /* 0042ecb0 JNE 0x42ecba */
    c->eip = 0x42ecb0u; recomp_jump(c, 0x42ecb2u); return;
}
__attribute__((noinline)) void fn_0042ecb2(X86 *RECOMP_CTX c) {
    {   /* 0042ecb2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042ecb3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0042ecb4 MOV AL,BL */
    {   /* 0042ecb6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042ecb7 RET 0x4 */
}
__attribute__((noinline)) void fn_0042ecba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xa3b72cu);  /* 0042ecba MOV EAX,dword ptr [0xa3b72c] */
    {   /* 0042ecbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ecc0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042ecc2 MOV ECX,ESI */
    {   /* 0042ecc4 CALL 0x70a2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ecc9u);
        recomp_call(c, 0x70a2a0u);
    }
    c->eip = 0x42ecc4u; recomp_jump(c, 0x42ecc9u); return;
}
__attribute__((noinline)) void fn_0042ecc9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0042ecc9 MOV ECX,ESI */
    {   /* 0042eccb CALL 0x70a1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ecd0u);
        recomp_call(c, 0x70a1b0u);
    }
    c->eip = 0x42eccbu; recomp_jump(c, 0x42ecd0u); return;
}
__attribute__((noinline)) void fn_0042ecd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 0042ecd0 MOV ECX,dword ptr [ESI + 0x18] */
    {   /* 0042ecd3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ecd4 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ecd9u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42ecd4u; recomp_jump(c, 0x42ecd9u); return;
}
__attribute__((noinline)) void fn_0042ecd9(X86 *RECOMP_CTX c) {
    {   /* 0042ecd9 ADD ESP,0x4 */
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
    {   /* 0042ecdc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0042ecdd MOV ECX,0xaae940 */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 0042ece2 MOV dword ptr [ESI + 0xc],EDI */
    {   /* 0042ece5 CALL 0x401dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42eceau);
        recomp_call(c, 0x401dc0u);
    }
    c->eip = 0x42ece5u; recomp_jump(c, 0x42eceau); return;
}
__attribute__((noinline)) void fn_0042ecea(X86 *RECOMP_CTX c) {
    {   /* 0042ecea TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0042ecec MOV dword ptr [ESI + 0x18],EAX */
    if (!c->eflags_zf) { c->eip = 0x42ecefu; recomp_jump(c, 0x42ed0au); return; }  /* 0042ecef JNE 0x42ed0a */
    c->eip = 0x42ecefu; recomp_jump(c, 0x42ecf1u); return;
}
__attribute__((noinline)) void fn_0042ecf1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xab0ba8u);  /* 0042ecf1 MOV EDX,dword ptr [0xab0ba8] */
    c->r[0] = c->r[2];  /* 0042ecf7 MOV EAX,EDX */
    {   /* 0042ecf9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 0042ecfa MOV dword ptr [ESI + 0xc],EDX */
    {   /* 0042ecfd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ed02u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x42ecfdu; recomp_jump(c, 0x42ed02u); return;
}
__attribute__((noinline)) void fn_0042ed02(X86 *RECOMP_CTX c) {
    {   /* 0042ed02 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0042ed05 MOV dword ptr [ESI + 0x18],EAX */
    {   /* 0042ed08 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42ed08u; recomp_jump(c, 0x42ed0au); return;
}
__attribute__((noinline)) void fn_0042ed0a(X86 *RECOMP_CTX c) {
    {   /* 0042ed0a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x148u), (uint32_t)(0x0u));  /* 0042ed0b MOV dword ptr [ESI + 0x148],0x0 */
    wr32((c->r[6] + 0x14cu), (uint32_t)(0x0u));  /* 0042ed15 MOV dword ptr [ESI + 0x14c],0x0 */
    {   /* 0042ed1f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0042ed20 MOV AL,BL */
    {   /* 0042ed22 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042ed23 RET 0x4 */
}
__attribute__((noinline)) void fn_0042ed30(X86 *RECOMP_CTX c) {
    {   /* 0042ed30 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ed32 PUSH 0x975c98 */
        uint32_t v_ = 0x975c98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0042ed37 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0042ed3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0042ed3e MOV dword ptr FS:[0x0],ESP */
    {   /* 0042ed45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ed46 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042ed47 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0042ed49 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0x9f216cu));  /* 0042ed4d MOV dword ptr [ESI],0x9f216c */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x24u))) & 0xffu);  /* 0042ed53 MOV AL,byte ptr [ESI + 0x24] */
    {   /* 0042ed56 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0042ed58 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x42ed60u; recomp_jump(c, 0x42ed7au); return; }  /* 0042ed60 JE 0x42ed7a */
    c->eip = 0x42ed60u; recomp_jump(c, 0x42ed62u); return;
}
__attribute__((noinline)) void fn_0042ed62(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0042ed62 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0042ed65 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42ed67u; recomp_jump(c, 0x42ed7au); return; }  /* 0042ed67 JE 0x42ed7a */
    c->eip = 0x42ed67u; recomp_jump(c, 0x42ed69u); return;
}
__attribute__((noinline)) void fn_0042ed69(X86 *RECOMP_CTX c) {
    {   /* 0042ed69 CALL 0x70a1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ed6eu);
        recomp_call(c, 0x70a1b0u);
    }
    c->eip = 0x42ed69u; recomp_jump(c, 0x42ed6eu); return;
}
__attribute__((noinline)) void fn_0042ed6e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0042ed6e MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0042ed71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ed72 CALL 0x960d39 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ed77u);
        recomp_call(c, 0x960d39u);
    }
    c->eip = 0x42ed72u; recomp_jump(c, 0x42ed77u); return;
}
__attribute__((noinline)) void fn_0042ed77(X86 *RECOMP_CTX c) {
    {   /* 0042ed77 ADD ESP,0x4 */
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
    c->eip = 0x42ed77u; recomp_jump(c, 0x42ed7au); return;
}
__attribute__((noinline)) void fn_0042ed7a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0042ed7a MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0042ed7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ed7e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ed83u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42ed7eu; recomp_jump(c, 0x42ed83u); return;
}
__attribute__((noinline)) void fn_0042ed83(X86 *RECOMP_CTX c) {
    {   /* 0042ed83 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 0042ed86 MOV ECX,ESI */
    wr32((c->r[6] + 0x18u), (uint32_t)(0x0u));  /* 0042ed88 MOV dword ptr [ESI + 0x18],0x0 */
    wr32((c->r[6] + 0x1cu), (uint32_t)(0x0u));  /* 0042ed8f MOV dword ptr [ESI + 0x1c],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0042ed96 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0042ed9e CALL 0x70a260 */
        c->r[4] -= 4; wr32(c->r[4], 0x42eda3u);
        recomp_call(c, 0x70a260u);
    }
    c->eip = 0x42ed9eu; recomp_jump(c, 0x42eda3u); return;
}
__attribute__((noinline)) void fn_0042eda3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0042eda3 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0042eda7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042eda8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042edaf ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042edb2 RET */
}
__attribute__((noinline)) void fn_0042edc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0042edc0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0042edc6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042edc8 PUSH 0x975cbe */
        uint32_t v_ = 0x975cbeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042edcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0042edce MOV dword ptr FS:[0x0],ESP */
    {   /* 0042edd5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042edd6 MOV ESI,ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xad5e00u)) & 0xffu);  /* 0042edd8 MOV CL,byte ptr [0xad5e00] */
    c->r[0] = 0x1u;  /* 0042edde MOV EAX,0x1 */
    {   /* 0042ede3 TEST AL,CL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42ede5u; recomp_jump(c, 0x42ee14u); return; }  /* 0042ede5 JNE 0x42ee14 */
    c->eip = 0x42ede5u; recomp_jump(c, 0x42ede7u); return;
}
__attribute__((noinline)) void fn_0042ede7(X86 *RECOMP_CTX c) {
    {   /* 0042ede7 OR dword ptr [0xad5e00],EAX */
        uint32_t ad_ = 0xad5e00u;
        uint32_t r_ = (rd32(ad_) | c->r[0]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0xad5d80u;  /* 0042eded MOV ECX,0xad5d80 */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0042edf2 MOV dword ptr [ESP + 0xc],0x0 */
    {   /* 0042edfa CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x42edffu);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x42edfau; recomp_jump(c, 0x42edffu); return;
}
__attribute__((noinline)) void fn_0042edff(X86 *RECOMP_CTX c) {
    {   /* 0042edff PUSH 0x9de620 */
        uint32_t v_ = 0x9de620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ee04 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x42ee09u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x42ee04u; recomp_jump(c, 0x42ee09u); return;
}
__attribute__((noinline)) void fn_0042ee09(X86 *RECOMP_CTX c) {
    {   /* 0042ee09 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(0xffffffffu));  /* 0042ee0c MOV dword ptr [ESP + 0xc],0xffffffff */
    c->eip = 0x42ee0cu; recomp_jump(c, 0x42ee14u); return;
}
__attribute__((noinline)) void fn_0042ee14(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0042ee14 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0042ee17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42ee19u; recomp_jump(c, 0x42ee26u); return; }  /* 0042ee19 JNE 0x42ee26 */
    c->eip = 0x42ee19u; recomp_jump(c, 0x42ee1bu); return;
}
__attribute__((noinline)) void fn_0042ee1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042ee1b MOV EAX,dword ptr [ESI] */
    {   /* 0042ee1d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ee1f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042ee21 MOV ECX,ESI */
    {   /* 0042ee23 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x42ee26u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ee23u; recomp_jump(c, 0x42ee26u); return;
}
__attribute__((noinline)) void fn_0042ee26(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0042ee26 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0042ee2a MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0042ee2e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ee2f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042ee30 MOV ECX,ESI */
    {   /* 0042ee32 CALL 0x70a300 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ee37u);
        recomp_call(c, 0x70a300u);
    }
    c->eip = 0x42ee32u; recomp_jump(c, 0x42ee37u); return;
}
__attribute__((noinline)) void fn_0042ee37(X86 *RECOMP_CTX c) {
    {   /* 0042ee37 ADD dword ptr [ESI + 0x148],EAX */
        uint32_t ad_ = (c->r[6] + 0x148u);
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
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
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0042ee3d MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042ee41 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042ee48 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042ee49 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042ee4c RET 0x8 */
}
__attribute__((noinline)) void fn_0042ee50(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0042ee50 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0042ee54 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42ee56u; recomp_jump(c, 0x42ee69u); return; }  /* 0042ee56 JE 0x42ee69 */
    c->eip = 0x42ee56u; recomp_jump(c, 0x42ee58u); return;
}
__attribute__((noinline)) void fn_0042ee58(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(0x42eb90u));  /* 0042ee58 MOV dword ptr [ECX + 0x4],0x42eb90 */
    wr32((c->r[1] + 0x8u), (uint32_t)(0x42ebd0u));  /* 0042ee5f MOV dword ptr [ECX + 0x8],0x42ebd0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042ee66 RET 0x4 */
}
__attribute__((noinline)) void fn_0042ee69(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(0x42eb50u));  /* 0042ee69 MOV dword ptr [ECX + 0x4],0x42eb50 */
    wr32((c->r[1] + 0x8u), (uint32_t)(0x42eb70u));  /* 0042ee70 MOV dword ptr [ECX + 0x8],0x42eb70 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042ee77 RET 0x4 */
}
__attribute__((noinline)) void fn_0042ee80(X86 *RECOMP_CTX c) {
    {   /* 0042ee80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ee81 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0042ee82 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[7] + 0x4u))) & 0xffffu);  /* 0042ee86 MOV AX,word ptr [EDI + 0x4] */
    {   /* 0042ee8a CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0042ee8e MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x42ee90u; recomp_jump(c, 0x42ee9fu); return; }  /* 0042ee90 JNE 0x42ee9f */
    c->eip = 0x42ee90u; recomp_jump(c, 0x42ee92u); return;
}
__attribute__((noinline)) void fn_0042ee92(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0042ee92 MOV EAX,dword ptr [EDI] */
    {   /* 0042ee94 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ee95 CALL 0x962976 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ee9au);
        recomp_call(c, 0x962976u);
    }
    c->eip = 0x42ee95u; recomp_jump(c, 0x42ee9au); return;
}
__attribute__((noinline)) void fn_0042ee9a(X86 *RECOMP_CTX c) {
    {   /* 0042ee9a ADD ESP,0x4 */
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
    c->eip = 0x42ee9du; recomp_jump(c, 0x42eea2u); return;  /* 0042ee9d JMP 0x42eea2 */
}
__attribute__((noinline)) void fn_0042ee9f(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0042ee9f MOVZX EAX,AX */
    c->eip = 0x42ee9fu; recomp_jump(c, 0x42eea2u); return;
}
__attribute__((noinline)) void fn_0042eea2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0042eea2 MOV ECX,dword ptr [EDI] */
    {   /* 0042eea4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 0042eea6 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0042eeaa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] + c->r[0] + 0x2u);  /* 0042eeab LEA EAX,dword ptr [EAX + EAX*0x1 + 0x2] */
    {   /* 0042eeaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eeb0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042eeb1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x1u));  /* 0042eeb2 MOV dword ptr [ESP + 0x20],0x1 */
    {   /* 0042eeba CALL dword ptr [ESI + 0x8] */
        uint32_t t_ = rd32((c->r[6] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x42eebdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42eebau; recomp_jump(c, 0x42eebdu); return;
}
__attribute__((noinline)) void fn_0042eebd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x148u));  /* 0042eebd MOV EDX,dword ptr [ESI + 0x148] */
    {   /* 0042eec3 ADD ESP,0x14 */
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
    {   /* 0042eec6 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    {   /* 0042eec8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x148u), (uint32_t)(c->r[2]));  /* 0042eec9 MOV dword ptr [ESI + 0x148],EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 0042eecf SHR EAX,0x1 */
    {   /* 0042eed1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042eed2 RET 0x4 */
}
__attribute__((noinline)) void fn_0042eee0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0042eee0 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + 0x4u))) & 0xffffu);  /* 0042eee4 MOV AX,word ptr [EDX + 0x4] */
    {   /* 0042eee8 CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042eeec PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042eeed MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x42eeefu; recomp_jump(c, 0x42ef03u); return; }  /* 0042eeef JNE 0x42ef03 */
    c->eip = 0x42eeefu; recomp_jump(c, 0x42eef1u); return;
}
__attribute__((noinline)) void fn_0042eef1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[2]);  /* 0042eef1 MOV EAX,dword ptr [EDX] */
    {   /* 0042eef3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x1u);  /* 0042eef4 LEA EDI,dword ptr [EAX + 0x1] */
    c->eip = 0x42eef4u; recomp_jump(c, 0x42eef7u); return;
}
__attribute__((noinline)) void fn_0042eef7(X86 *RECOMP_CTX c) {
L_0042eef7: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0042eef7 MOV CL,byte ptr [EAX] */
    {   /* 0042eef9 INC EAX */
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
    {   /* 0042eefa TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042eef7u); }  /* 0042eefc JNE 0x42eef7 */
    c->eip = 0x42eefcu; recomp_jump(c, 0x42eefeu); return;
}
__attribute__((noinline)) void fn_0042eefe(X86 *RECOMP_CTX c) {
    {   /* 0042eefe SUB EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 0042ef00 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x42ef01u; recomp_jump(c, 0x42ef06u); return;  /* 0042ef01 JMP 0x42ef06 */
}
__attribute__((noinline)) void fn_0042ef03(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0042ef03 MOVZX EAX,AX */
    c->eip = 0x42ef03u; recomp_jump(c, 0x42ef06u); return;
}
__attribute__((noinline)) void fn_0042ef06(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[2]);  /* 0042ef06 MOV ECX,dword ptr [EDX] */
    {   /* 0042ef08 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0042ef0a LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0042ef0e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ef0f INC EAX */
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
    {   /* 0042ef10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ef11 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ef12 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 0042ef13 MOV dword ptr [ESP + 0x1c],0x1 */
    {   /* 0042ef1b CALL dword ptr [ESI + 0x8] */
        uint32_t t_ = rd32((c->r[6] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x42ef1eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ef1bu; recomp_jump(c, 0x42ef1eu); return;
}
__attribute__((noinline)) void fn_0042ef1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x148u));  /* 0042ef1e MOV ECX,dword ptr [ESI + 0x148] */
    {   /* 0042ef24 ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    {   /* 0042ef26 ADD ESP,0x14 */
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
    wr32((c->r[6] + 0x148u), (uint32_t)(c->r[1]));  /* 0042ef29 MOV dword ptr [ESI + 0x148],ECX */
    {   /* 0042ef2f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042ef30 RET 0x4 */
}
__attribute__((noinline)) void fn_0042ef40(X86 *RECOMP_CTX c) {
    {   /* 0042ef40 SUB ESP,0x8 */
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
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0042ef43 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0042ef47 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ef48 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ef49 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x1u;  /* 0042ef4a MOV EDI,0x1 */
    {   /* 0042ef4f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042ef51 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042ef53 CMP EAX,EDI */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0042ef55 MOV dword ptr [ESP + 0xc],ECX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42ef59u; recomp_jump(c, 0x42efb8u); return; }  /* 0042ef59 JBE 0x42efb8 */
    c->eip = 0x42ef59u; recomp_jump(c, 0x42ef5bu); return;
}
__attribute__((noinline)) void fn_0042ef5b(X86 *RECOMP_CTX c) {
    {   /* 0042ef5b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0042ef5c MOV EBP,dword ptr [ESP + 0x1c] */
    c->eip = 0x42ef60u; recomp_jump(c, 0x42ef66u); return;  /* 0042ef60 JMP 0x42ef66 */
}
__attribute__((noinline)) void fn_0042ef62(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042ef62 MOV ECX,dword ptr [ESP + 0x10] */
    c->eip = 0x42ef62u; recomp_jump(c, 0x42ef66u); return;
}
__attribute__((noinline)) void fn_0042ef66(X86 *RECOMP_CTX c) {
    {   /* 0042ef66 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0042ef68 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0042ef6c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ef6d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 0042ef6f LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0042ef73 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ef74 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 0042ef75 MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 0042ef7d CALL dword ptr [ECX + 0x4] */
        uint32_t t_ = rd32((c->r[1] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x42ef80u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ef7du; recomp_jump(c, 0x42ef80u); return;
}
__attribute__((noinline)) void fn_0042ef80(X86 *RECOMP_CTX c) {
    {   /* 0042ef80 ADD ESP,0x14 */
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
    {   /* 0042ef83 ADD EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    {   /* 0042ef85 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x42ef88u; recomp_jump(c, 0x42efa8u); return; }  /* 0042ef88 JNE 0x42efa8 */
    c->eip = 0x42ef88u; recomp_jump(c, 0x42ef8au); return;
}
__attribute__((noinline)) void fn_0042ef8a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 0042ef8a MOV AL,byte ptr [ESP + 0x1c] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x24u)));  /* 0042ef8e MOVZX EDX,word ptr [ESP + 0x24] */
    c->r[1] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0042ef93 MOVSX ECX,AL */
    {   /* 0042ef96 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42ef98u; recomp_jump(c, 0x42efa8u); return; }  /* 0042ef98 JE 0x42efa8 */
    c->eip = 0x42ef98u; recomp_jump(c, 0x42ef9au); return;
}
__attribute__((noinline)) void fn_0042ef9a(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + c->r[5] + 0xffffffffu), (uint8_t)((uint8_t)c->r[0]));  /* 0042ef9a MOV byte ptr [EDI + EBP*0x1 + -0x1],AL */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0042ef9e MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0042efa2 INC ESI */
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
    {   /* 0042efa3 INC EDI */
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
    {   /* 0042efa4 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x42efa6u; recomp_jump(c, 0x42ef62u); return; }  /* 0042efa6 JB 0x42ef62 */
    c->eip = 0x42efa6u; recomp_jump(c, 0x42efa8u); return;
}
__attribute__((noinline)) void fn_0042efa8(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + c->r[5]), (uint8_t)(0x0u));  /* 0042efa8 MOV byte ptr [ESI + EBP*0x1],0x0 */
    {   /* 0042efac POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042efad POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042efae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0042efaf MOV EAX,EBX */
    {   /* 0042efb1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042efb2 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0042efb5 RET 0xc */
}
__attribute__((noinline)) void fn_0042efb8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0042efb8 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0042efbc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + c->r[0]), (uint8_t)(0x0u));  /* 0042efbd MOV byte ptr [ESI + EAX*0x1],0x0 */
    {   /* 0042efc1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0042efc2 MOV EAX,EBX */
    {   /* 0042efc4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042efc5 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0042efc8 RET 0xc */
}
__attribute__((noinline)) void fn_0042efd0(X86 *RECOMP_CTX c) {
    {   /* 0042efd0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0042efd1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0042efd5 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042efd7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0042efd8 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0042efdc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042efdd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042efde MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x42efe0u; recomp_jump(c, 0x42eff1u); return; }  /* 0042efe0 JE 0x42eff1 */
    c->eip = 0x42efe0u; recomp_jump(c, 0x42efe2u); return;
}
__attribute__((noinline)) void fn_0042efe2(X86 *RECOMP_CTX c) {
    {   /* 0042efe2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042efe3 CALL 0x962976 */
        c->r[4] -= 4; wr32(c->r[4], 0x42efe8u);
        recomp_call(c, 0x962976u);
    }
    c->eip = 0x42efe3u; recomp_jump(c, 0x42efe8u); return;
}
__attribute__((noinline)) void fn_0042efe8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0042efe8 MOV ESI,EAX */
    {   /* 0042efea ADD ESP,0x4 */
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
    {   /* 0042efed CMP ESI,EBP */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x42efefu; recomp_jump(c, 0x42eff3u); return; }  /* 0042efef JA 0x42eff3 */
    c->eip = 0x42efefu; recomp_jump(c, 0x42eff1u); return;
}
__attribute__((noinline)) void fn_0042eff1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[5];  /* 0042eff1 MOV ESI,EBP */
    c->eip = 0x42eff1u; recomp_jump(c, 0x42eff3u); return;
}
__attribute__((noinline)) void fn_0042eff3(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x6u)));  /* 0042eff3 MOVZX EAX,word ptr [EDI + 0x6] */
    {   /* 0042eff7 CMP ESI,EAX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x42eff9u; recomp_jump(c, 0x42f042u); return; }  /* 0042eff9 JA 0x42f042 */
    c->eip = 0x42eff9u; recomp_jump(c, 0x42effbu); return;
}
__attribute__((noinline)) void fn_0042effb(X86 *RECOMP_CTX c) {
    {   /* 0042effb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42effdu; recomp_jump(c, 0x42f01au); return; }  /* 0042effd JE 0x42f01a */
    c->eip = 0x42effdu; recomp_jump(c, 0x42efffu); return;
}
__attribute__((noinline)) void fn_0042efff(X86 *RECOMP_CTX c) {
    {   /* 0042efff TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f001u; recomp_jump(c, 0x42f011u); return; }  /* 0042f001 JE 0x42f011 */
    c->eip = 0x42f001u; recomp_jump(c, 0x42f003u); return;
}
__attribute__((noinline)) void fn_0042f003(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0042f003 MOV ECX,dword ptr [EDI] */
    {   /* 0042f005 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f006 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f007 CALL 0x9629b6 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f00cu);
        recomp_call(c, 0x9629b6u);
    }
    c->eip = 0x42f007u; recomp_jump(c, 0x42f00cu); return;
}
__attribute__((noinline)) void fn_0042f00c(X86 *RECOMP_CTX c) {
    {   /* 0042f00c ADD ESP,0x8 */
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
    c->eip = 0x42f00fu; recomp_jump(c, 0x42f08du); return;  /* 0042f00f JMP 0x42f08d */
}
__attribute__((noinline)) void fn_0042f011(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0042f011 MOV EDX,dword ptr [EDI] */
    wr16(c->r[2], (uint16_t)(0x0u));  /* 0042f013 MOV word ptr [EDX],0x0 */
    c->eip = 0x42f018u; recomp_jump(c, 0x42f08du); return;  /* 0042f018 JMP 0x42f08d */
}
__attribute__((noinline)) void fn_0042f01a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0042f01a MOV EAX,dword ptr [EDI] */
    {   /* 0042f01c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f01d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f022u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42f01du; recomp_jump(c, 0x42f022u); return;
}
__attribute__((noinline)) void fn_0042f022(X86 *RECOMP_CTX c) {
    {   /* 0042f022 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 0042f024 MOVZX EAX,SI */
    {   /* 0042f027 ADD ESP,0x4 */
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
    wr16((c->r[7] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0042f02a MOV word ptr [EDI + 0x4],AX */
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 0042f02e MOV dword ptr [EDI],ESI */
    wr16((c->r[7] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 0042f030 MOV word ptr [EDI + 0x6],SI */
    {   /* 0042f034 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f035 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f037 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f039 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042f03a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042f03b SETNE AL */
    {   /* 0042f03e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042f03f RET 0x8 */
}
__attribute__((noinline)) void fn_0042f042(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 0042f042 MOV EBP,dword ptr [EDI] */
    c->r[1] = (c->r[6] + c->r[6] + 0x2u);  /* 0042f044 LEA ECX,dword ptr [ESI + ESI*0x1 + 0x2] */
    {   /* 0042f048 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f049 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f04eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x42f049u; recomp_jump(c, 0x42f04eu); return;
}
__attribute__((noinline)) void fn_0042f04e(X86 *RECOMP_CTX c) {
    {   /* 0042f04e ADD ESP,0x4 */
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
    {   /* 0042f051 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0042f053 MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x42f055u; recomp_jump(c, 0x42f06eu); return; }  /* 0042f055 JE 0x42f06e */
    c->eip = 0x42f055u; recomp_jump(c, 0x42f057u); return;
}
__attribute__((noinline)) void fn_0042f057(X86 *RECOMP_CTX c) {
    {   /* 0042f057 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f059u; recomp_jump(c, 0x42f067u); return; }  /* 0042f059 JE 0x42f067 */
    c->eip = 0x42f059u; recomp_jump(c, 0x42f05bu); return;
}
__attribute__((noinline)) void fn_0042f05b(X86 *RECOMP_CTX c) {
    {   /* 0042f05b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f05c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f05d CALL 0x9629b6 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f062u);
        recomp_call(c, 0x9629b6u);
    }
    c->eip = 0x42f05du; recomp_jump(c, 0x42f062u); return;
}
__attribute__((noinline)) void fn_0042f062(X86 *RECOMP_CTX c) {
    {   /* 0042f062 ADD ESP,0x8 */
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
    c->eip = 0x42f065u; recomp_jump(c, 0x42f070u); return;  /* 0042f065 JMP 0x42f070 */
}
__attribute__((noinline)) void fn_0042f067(X86 *RECOMP_CTX c) {
    wr16(c->r[0], (uint16_t)(0x0u));  /* 0042f067 MOV word ptr [EAX],0x0 */
    c->eip = 0x42f06cu; recomp_jump(c, 0x42f070u); return;  /* 0042f06c JMP 0x42f070 */
}
__attribute__((noinline)) void fn_0042f06e(X86 *RECOMP_CTX c) {
    {   /* 0042f06e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42f06eu; recomp_jump(c, 0x42f070u); return;
}
__attribute__((noinline)) void fn_0042f070(X86 *RECOMP_CTX c) {
    {   /* 0042f070 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f071 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f076u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42f071u; recomp_jump(c, 0x42f076u); return;
}
__attribute__((noinline)) void fn_0042f076(X86 *RECOMP_CTX c) {
    {   /* 0042f076 ADD ESP,0x4 */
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
    {   /* 0042f079 CMP ESI,0xffff */
        uint32_t a_ = c->r[6], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 0042f07f MOVZX EAX,SI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42f082u; recomp_jump(c, 0x42f089u); return; }  /* 0042f082 JBE 0x42f089 */
    c->eip = 0x42f082u; recomp_jump(c, 0x42f084u); return;
}
__attribute__((noinline)) void fn_0042f084(X86 *RECOMP_CTX c) {
    c->r[0] = 0xffffu;  /* 0042f084 MOV EAX,0xffff */
    c->eip = 0x42f084u; recomp_jump(c, 0x42f089u); return;
}
__attribute__((noinline)) void fn_0042f089(X86 *RECOMP_CTX c) {
    wr16((c->r[7] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0042f089 MOV word ptr [EDI + 0x6],AX */
    c->eip = 0x42f089u; recomp_jump(c, 0x42f08du); return;
}
__attribute__((noinline)) void fn_0042f08d(X86 *RECOMP_CTX c) {
    {   /* 0042f08d CMP ESI,0xffff */
        uint32_t a_ = c->r[6], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x42f093u; recomp_jump(c, 0x42f0aau); return; }  /* 0042f093 JA 0x42f0aa */
    c->eip = 0x42f093u; recomp_jump(c, 0x42f095u); return;
}
__attribute__((noinline)) void fn_0042f095(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 0042f095 MOVZX EAX,SI */
    wr16((c->r[7] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0042f098 MOV word ptr [EDI + 0x4],AX */
    {   /* 0042f09c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f09d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f09f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f0a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042f0a2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042f0a3 SETNE AL */
    {   /* 0042f0a6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042f0a7 RET 0x8 */
}
__attribute__((noinline)) void fn_0042f0aa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xffffu;  /* 0042f0aa MOV EAX,0xffff */
    wr16((c->r[7] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0042f0af MOV word ptr [EDI + 0x4],AX */
    {   /* 0042f0b3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f0b4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f0b6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f0b8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042f0b9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042f0ba SETNE AL */
    {   /* 0042f0bd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042f0be RET 0x8 */
}
__attribute__((noinline)) void fn_0042f0d0(X86 *RECOMP_CTX c) {
    {   /* 0042f0d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0042f0d1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0042f0d5 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f0d7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042f0d8 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x42f0dau; recomp_jump(c, 0x42f164u); return; }  /* 0042f0da JE 0x42f164 */
    c->eip = 0x42f0dau; recomp_jump(c, 0x42f0e0u); return;
}
__attribute__((noinline)) void fn_0042f0e0(X86 *RECOMP_CTX c) {
    {   /* 0042f0e0 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x42f0e3u; recomp_jump(c, 0x42f15au); return; }  /* 0042f0e3 JE 0x42f15a */
    c->eip = 0x42f0e3u; recomp_jump(c, 0x42f0e5u); return;
}
__attribute__((noinline)) void fn_0042f0e5(X86 *RECOMP_CTX c) {
    {   /* 0042f0e5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f0e6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f0e7 CALL 0x962976 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f0ecu);
        recomp_call(c, 0x962976u);
    }
    c->eip = 0x42f0e7u; recomp_jump(c, 0x42f0ecu); return;
}
__attribute__((noinline)) void fn_0042f0ec(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0042f0ec MOV EDI,EAX */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x4u))) & 0xffffu);  /* 0042f0ee MOV AX,word ptr [ESI + 0x4] */
    {   /* 0042f0f2 ADD ESP,0x4 */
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
    {   /* 0042f0f5 CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42f0f9u; recomp_jump(c, 0x42f108u); return; }  /* 0042f0f9 JNE 0x42f108 */
    c->eip = 0x42f0f9u; recomp_jump(c, 0x42f0fbu); return;
}
__attribute__((noinline)) void fn_0042f0fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042f0fb MOV EAX,dword ptr [ESI] */
    {   /* 0042f0fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f0fe CALL 0x962976 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f103u);
        recomp_call(c, 0x962976u);
    }
    c->eip = 0x42f0feu; recomp_jump(c, 0x42f103u); return;
}
__attribute__((noinline)) void fn_0042f103(X86 *RECOMP_CTX c) {
    {   /* 0042f103 ADD ESP,0x4 */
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
    c->eip = 0x42f106u; recomp_jump(c, 0x42f10bu); return;  /* 0042f106 JMP 0x42f10b */
}
__attribute__((noinline)) void fn_0042f108(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0042f108 MOVZX EAX,AX */
    c->eip = 0x42f108u; recomp_jump(c, 0x42f10bu); return;
}
__attribute__((noinline)) void fn_0042f10b(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x6u)));  /* 0042f10b MOVZX ECX,word ptr [ESI + 0x6] */
    {   /* 0042f10f ADD EAX,EDI */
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
    {   /* 0042f111 CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f113 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42f114u; recomp_jump(c, 0x42f134u); return; }  /* 0042f114 JBE 0x42f134 */
    c->eip = 0x42f114u; recomp_jump(c, 0x42f116u); return;
}
__attribute__((noinline)) void fn_0042f116(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0042f116 MOV EDX,dword ptr [ESI] */
    {   /* 0042f118 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f119 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f11a MOV ECX,ESI */
    {   /* 0042f11c CALL 0x42efd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f121u);
        recomp_call(c, 0x42efd0u);
    }
    c->eip = 0x42f11cu; recomp_jump(c, 0x42f121u); return;
}
__attribute__((noinline)) void fn_0042f121(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042f121 MOV EAX,dword ptr [ESI] */
    {   /* 0042f123 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f124 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f125 CALL 0x96298c */
        c->r[4] -= 4; wr32(c->r[4], 0x42f12au);
        recomp_call(c, 0x96298cu);
    }
    c->eip = 0x42f125u; recomp_jump(c, 0x42f12au); return;
}
__attribute__((noinline)) void fn_0042f12a(X86 *RECOMP_CTX c) {
    {   /* 0042f12a ADD ESP,0x8 */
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
    c->r[0] = c->r[6];  /* 0042f12d MOV EAX,ESI */
    {   /* 0042f12f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042f130 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f131 RET 0x4 */
}
__attribute__((noinline)) void fn_0042f134(X86 *RECOMP_CTX c) {
    {   /* 0042f134 CMP EAX,0xffff */
        uint32_t a_ = c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0042f139 MOVZX EAX,AX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42f13cu; recomp_jump(c, 0x42f143u); return; }  /* 0042f13c JBE 0x42f143 */
    c->eip = 0x42f13cu; recomp_jump(c, 0x42f13eu); return;
}
__attribute__((noinline)) void fn_0042f13e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xffffu;  /* 0042f13e MOV EAX,0xffff */
    c->eip = 0x42f13eu; recomp_jump(c, 0x42f143u); return;
}
__attribute__((noinline)) void fn_0042f143(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0042f143 MOV word ptr [ESI + 0x4],AX */
    c->r[0] = rd32(c->r[6]);  /* 0042f147 MOV EAX,dword ptr [ESI] */
    {   /* 0042f149 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f14a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f14b CALL 0x96298c */
        c->r[4] -= 4; wr32(c->r[4], 0x42f150u);
        recomp_call(c, 0x96298cu);
    }
    c->eip = 0x42f14bu; recomp_jump(c, 0x42f150u); return;
}
__attribute__((noinline)) void fn_0042f150(X86 *RECOMP_CTX c) {
    {   /* 0042f150 ADD ESP,0x8 */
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
    c->r[0] = c->r[6];  /* 0042f153 MOV EAX,ESI */
    {   /* 0042f155 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042f156 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f157 RET 0x4 */
}
__attribute__((noinline)) void fn_0042f15a(X86 *RECOMP_CTX c) {
    {   /* 0042f15a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f15c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f15d MOV ECX,ESI */
    {   /* 0042f15f CALL 0x42efd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f164u);
        recomp_call(c, 0x42efd0u);
    }
    c->eip = 0x42f15fu; recomp_jump(c, 0x42f164u); return;
}
__attribute__((noinline)) void fn_0042f164(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0042f164 MOV EAX,ESI */
    {   /* 0042f166 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042f167 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f168 RET 0x4 */
}
__attribute__((noinline)) void fn_0042f170(X86 *RECOMP_CTX c) {
    {   /* 0042f170 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f172 PUSH 0x975c98 */
        uint32_t v_ = 0x975c98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0042f177 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0042f17d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0042f17e MOV dword ptr FS:[0x0],ESP */
    {   /* 0042f185 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f186 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f187 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f188 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042f189 MOV ESI,ECX */
    {   /* 0042f18b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0042f18c MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0042f190 CALL 0x70c3c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f195u);
        recomp_call(c, 0x70c3c0u);
    }
    c->eip = 0x42f190u; recomp_jump(c, 0x42f195u); return;
}
__attribute__((noinline)) void fn_0042f195(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0042f195 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0042f199 MOV EBP,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0042f19d MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0042f1a1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 0042f1a3 MOV dword ptr [ESI + 0x20],ECX */
    c->r[1] = c->r[5];  /* 0042f1a6 MOV ECX,EBP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0042f1a8 MOV dword ptr [ESP + 0x1c],EAX */
    wr32(c->r[6], (uint32_t)(0x9f216cu));  /* 0042f1ac MOV dword ptr [ESI],0x9f216c */
    wr32((c->r[6] + 0x4u), (uint32_t)(0x42eb50u));  /* 0042f1b2 MOV dword ptr [ESI + 0x4],0x42eb50 */
    wr32((c->r[6] + 0x8u), (uint32_t)(0x42eb70u));  /* 0042f1b9 MOV dword ptr [ESI + 0x8],0x42eb70 */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 0042f1c0 MOV dword ptr [ESI + 0xc],EDX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0042f1c3 MOV dword ptr [ESI + 0x10],EAX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0042f1c6 MOV dword ptr [ESI + 0x14],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0042f1c9 MOV dword ptr [ESI + 0x18],EAX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0042f1cc MOV dword ptr [ESI + 0x1c],EAX */
    wr32((c->r[6] + 0x148u), (uint32_t)(c->r[0]));  /* 0042f1cf MOV dword ptr [ESI + 0x148],EAX */
    wr32((c->r[6] + 0x144u), (uint32_t)(c->r[0]));  /* 0042f1d5 MOV dword ptr [ESI + 0x144],EAX */
    wr32((c->r[6] + 0x140u), (uint32_t)(c->r[0]));  /* 0042f1db MOV dword ptr [ESI + 0x140],EAX */
    wr32((c->r[6] + 0x150u), (uint32_t)(c->r[0]));  /* 0042f1e1 MOV dword ptr [ESI + 0x150],EAX */
    wr32((c->r[6] + 0x14cu), (uint32_t)(c->r[0]));  /* 0042f1e7 MOV dword ptr [ESI + 0x14c],EAX */
    wr8((c->r[6] + 0x28u), (uint8_t)((uint8_t)c->r[0]));  /* 0042f1ed MOV byte ptr [ESI + 0x28],AL */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 0042f1f0 MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(0xffffffffu));  /* 0042f1f3 MOV dword ptr [ESI + 0x30],0xffffffff */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 0042f1fa MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0042f1fd MOV dword ptr [ESI + 0x38],EAX */
    c->r[7] = (c->r[1] + 0x1u);  /* 0042f200 LEA EDI,dword ptr [ECX + 0x1] */
    c->eip = 0x42f200u; recomp_jump(c, 0x42f203u); return;
}
__attribute__((noinline)) void fn_0042f203(X86 *RECOMP_CTX c) {
L_0042f203: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0042f203 MOV DL,byte ptr [ECX] */
    {   /* 0042f205 INC ECX */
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
    {   /* 0042f206 CMP DL,AL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042f203u); }  /* 0042f208 JNE 0x42f203 */
    c->eip = 0x42f208u; recomp_jump(c, 0x42f20au); return;
}
__attribute__((noinline)) void fn_0042f20a(X86 *RECOMP_CTX c) {
    {   /* 0042f20a SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 0042f20c CMP ECX,0x104 */
        uint32_t a_ = c->r[1], b_ = 0x104u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[6] + 0x3cu);  /* 0042f212 LEA EBX,dword ptr [ESI + 0x3c] */
    if (c->eflags_cf) { c->eip = 0x42f215u; recomp_jump(c, 0x42f249u); return; }  /* 0042f215 JB 0x42f249 */
    c->eip = 0x42f215u; recomp_jump(c, 0x42f217u); return;
}
__attribute__((noinline)) void fn_0042f217(X86 *RECOMP_CTX c) {
    wr8(c->r[3], (uint8_t)((uint8_t)c->r[0]));  /* 0042f217 MOV byte ptr [EBX],AL */
    c->eip = 0x42f217u; recomp_jump(c, 0x42f219u); return;
}
__attribute__((noinline)) void fn_0042f219(X86 *RECOMP_CTX c) {
    {   /* 0042f219 CMP dword ptr [ESP + 0x28],EAX */
        uint32_t ad_ = (c->r[4] + 0x28u);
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
    if (!c->eflags_zf) { c->eip = 0x42f21du; recomp_jump(c, 0x42f232u); return; }  /* 0042f21d JNE 0x42f232 */
    c->eip = 0x42f21du; recomp_jump(c, 0x42f21fu); return;
}
__attribute__((noinline)) void fn_0042f21f(X86 *RECOMP_CTX c) {
    {   /* 0042f21f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f220 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f221 CALL 0x961409 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f226u);
        recomp_call(c, 0x961409u);
    }
    c->eip = 0x42f221u; recomp_jump(c, 0x42f226u); return;
}
__attribute__((noinline)) void fn_0042f226(X86 *RECOMP_CTX c) {
    {   /* 0042f226 ADD ESP,0x8 */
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
    {   /* 0042f229 CMP EAX,-0x1 */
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042f22c SETNE DL */
    wr8((c->r[6] + 0x24u), (uint8_t)((uint8_t)c->r[2]));  /* 0042f22f MOV byte ptr [ESI + 0x24],DL */
    c->eip = 0x42f22fu; recomp_jump(c, 0x42f232u); return;
}
__attribute__((noinline)) void fn_0042f232(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0042f232 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0042f236 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0042f237 MOV EAX,ESI */
    {   /* 0042f239 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042f23a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042f23b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042f23c MOV dword ptr FS:[0x0],ECX */
    {   /* 0042f243 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0042f246 RET 0x10 */
}
__attribute__((noinline)) void fn_0042f249(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[3];  /* 0042f249 MOV EDI,EBX */
    c->r[1] = c->r[5];  /* 0042f24b MOV ECX,EBP */
    {   /* 0042f24d SUB EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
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
    ;  /* 0042f24f NOP */
    c->eip = 0x42f24fu; recomp_jump(c, 0x42f250u); return;
}
__attribute__((noinline)) void fn_0042f250(X86 *RECOMP_CTX c) {
L_0042f250: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0042f250 MOV DL,byte ptr [ECX] */
    wr8((c->r[7] + c->r[1]), (uint8_t)((uint8_t)c->r[2]));  /* 0042f252 MOV byte ptr [EDI + ECX*0x1],DL */
    {   /* 0042f255 INC ECX */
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
    {   /* 0042f256 CMP DL,AL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042f250u); }  /* 0042f258 JNE 0x42f250 */
    c->eip = 0x42f258u; recomp_jump(c, 0x42f25au); return;
}
__attribute__((noinline)) void fn_0042f25a(X86 *RECOMP_CTX c) {
    {   /* 0042f25a CMP dword ptr [ESP + 0x28],0x1 */
        uint32_t ad_ = (c->r[4] + 0x28u);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42f25fu; recomp_jump(c, 0x42f219u); return; }  /* 0042f25f JNE 0x42f219 */
    c->eip = 0x42f25fu; recomp_jump(c, 0x42f261u); return;
}
__attribute__((noinline)) void fn_0042f261(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0042f261 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0042f265 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f266 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f267 MOV ECX,ESI */
    {   /* 0042f269 CALL 0x42e910 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f26eu);
        recomp_call(c, 0x42e910u);
    }
    c->eip = 0x42f269u; recomp_jump(c, 0x42f26eu); return;
}
__attribute__((noinline)) void fn_0042f26e(X86 *RECOMP_CTX c) {
    c->eip = 0x42f26eu; recomp_jump(c, 0x42f232u); return;  /* 0042f26e JMP 0x42f232 */
}
__attribute__((noinline)) void fn_0042f270(X86 *RECOMP_CTX c) {
    {   /* 0042f270 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042f271 MOV ESI,ECX */
    {   /* 0042f273 CALL 0x42ed30 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f278u);
        recomp_call(c, 0x42ed30u);
    }
    c->eip = 0x42f273u; recomp_jump(c, 0x42f278u); return;
}
__attribute__((noinline)) void fn_0042f278(X86 *RECOMP_CTX c) {
    {   /* 0042f278 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f27du; recomp_jump(c, 0x42f288u); return; }  /* 0042f27d JE 0x42f288 */
    c->eip = 0x42f27du; recomp_jump(c, 0x42f27fu); return;
}
__attribute__((noinline)) void fn_0042f27f(X86 *RECOMP_CTX c) {
    {   /* 0042f27f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f280 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f285u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42f280u; recomp_jump(c, 0x42f285u); return;
}
__attribute__((noinline)) void fn_0042f285(X86 *RECOMP_CTX c) {
    {   /* 0042f285 ADD ESP,0x4 */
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
    c->eip = 0x42f285u; recomp_jump(c, 0x42f288u); return;
}
__attribute__((noinline)) void fn_0042f288(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0042f288 MOV EAX,ESI */
    {   /* 0042f28a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f28b RET 0x4 */
}
__attribute__((noinline)) void fn_0042f290(X86 *RECOMP_CTX c) {
    {   /* 0042f290 SUB ESP,0x110 */
        uint32_t a_ = c->r[4], b_ = 0x110u;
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
    c->r[0] = rd32(0xad3404u);  /* 0042f296 MOV EAX,dword ptr [0xad3404] */
    {   /* 0042f29b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f29c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f29d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f29e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042f29f MOV EDI,ECX */
    wr32((c->r[4] + 0x11cu), (uint32_t)(c->r[0]));  /* 0042f2a1 MOV dword ptr [ESP + 0x11c],EAX */
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 0042f2a8 MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 0042f2ab TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42f2adu; recomp_jump(c, 0x42f2b8u); return; }  /* 0042f2ad JNE 0x42f2b8 */
    c->eip = 0x42f2adu; recomp_jump(c, 0x42f2afu); return;
}
__attribute__((noinline)) void fn_0042f2af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0042f2af MOV EAX,dword ptr [EDI] */
    {   /* 0042f2b1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f2b3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f2b5 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x42f2b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f2b5u; recomp_jump(c, 0x42f2b8u); return;
}
__attribute__((noinline)) void fn_0042f2b8(X86 *RECOMP_CTX c) {
    {   /* 0042f2b8 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f2ba XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f2bc XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 0042f2be MOV EDI,EDI */
    c->eip = 0x42f2beu; recomp_jump(c, 0x42f2c0u); return;
}
__attribute__((noinline)) void fn_0042f2c0(X86 *RECOMP_CTX c) {
    {   /* 0042f2c0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0042f2c2 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0042f2c6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f2c7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1fu);  /* 0042f2c9 LEA EDX,dword ptr [ESP + 0x1f] */
    {   /* 0042f2cd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f2ce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 0042f2cf MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 0042f2d7 CALL dword ptr [EDI + 0x4] */
        uint32_t t_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x42f2dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f2d7u; recomp_jump(c, 0x42f2dau); return;
}
__attribute__((noinline)) void fn_0042f2da(X86 *RECOMP_CTX c) {
    {   /* 0042f2da ADD ESP,0x14 */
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
    {   /* 0042f2dd ADD EBP,EAX */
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
    {   /* 0042f2df CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x42f2e2u; recomp_jump(c, 0x42f2ecu); return; }  /* 0042f2e2 JE 0x42f2ec */
    c->eip = 0x42f2e2u; recomp_jump(c, 0x42f2e4u); return;
}
__attribute__((noinline)) void fn_0042f2e4(X86 *RECOMP_CTX c) {
    {   /* 0042f2e4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 0042f2e6 MOV byte ptr [ESP + 0x13],AL */
    c->eip = 0x42f2eau; recomp_jump(c, 0x42f2f0u); return;  /* 0042f2ea JMP 0x42f2f0 */
}
__attribute__((noinline)) void fn_0042f2ec(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0042f2ec MOV AL,byte ptr [ESP + 0x13] */
    c->eip = 0x42f2ecu; recomp_jump(c, 0x42f2f0u); return;
}
__attribute__((noinline)) void fn_0042f2f0(X86 *RECOMP_CTX c) {
    {   /* 0042f2f0 CMP EBP,dword ptr [ESP + 0x128] */
        uint32_t a_ = c->r[5], b_ = rd32((c->r[4] + 0x128u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42f2f7u; recomp_jump(c, 0x42f2ffu); return; }  /* 0042f2f7 JBE 0x42f2ff */
    c->eip = 0x42f2f7u; recomp_jump(c, 0x42f2f9u); return;
}
__attribute__((noinline)) void fn_0042f2f9(X86 *RECOMP_CTX c) {
    {   /* 0042f2f9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 0042f2fb MOV byte ptr [ESP + 0x13],AL */
    c->eip = 0x42f2fbu; recomp_jump(c, 0x42f2ffu); return;
}
__attribute__((noinline)) void fn_0042f2ff(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + c->r[6] + 0x18u), (uint8_t)((uint8_t)c->r[0]));  /* 0042f2ff MOV byte ptr [ESP + ESI*0x1 + 0x18],AL */
    {   /* 0042f303 INC ESI */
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
    {   /* 0042f304 CMP ESI,0x103 */
        uint32_t a_ = c->r[6], b_ = 0x103u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f30au; recomp_jump(c, 0x42f310u); return; }  /* 0042f30a JE 0x42f310 */
    c->eip = 0x42f30au; recomp_jump(c, 0x42f30cu); return;
}
__attribute__((noinline)) void fn_0042f30c(X86 *RECOMP_CTX c) {
    {   /* 0042f30c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42f30eu; recomp_jump(c, 0x42f2c0u); return; }  /* 0042f30e JNE 0x42f2c0 */
    c->eip = 0x42f30eu; recomp_jump(c, 0x42f310u); return;
}
__attribute__((noinline)) void fn_0042f310(X86 *RECOMP_CTX c) {
    {   /* 0042f310 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + c->r[6] + 0x18u), (uint8_t)(0x0u));  /* 0042f312 MOV byte ptr [ESP + ESI*0x1 + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x42f317u; recomp_jump(c, 0x42f32cu); return; }  /* 0042f317 JE 0x42f32c */
    c->eip = 0x42f317u; recomp_jump(c, 0x42f319u); return;
}
__attribute__((noinline)) void fn_0042f319(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x124u));  /* 0042f319 MOV ECX,dword ptr [ESP + 0x124] */
    c->r[0] = (c->r[4] + 0x18u);  /* 0042f320 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0042f324 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f325 CALL 0x412a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f32au);
        recomp_call(c, 0x412a80u);
    }
    c->eip = 0x42f325u; recomp_jump(c, 0x42f32au); return;
}
__attribute__((noinline)) void fn_0042f32a(X86 *RECOMP_CTX c) {
    c->eip = 0x42f32au; recomp_jump(c, 0x42f33fu); return;  /* 0042f32a JMP 0x42f33f */
}
__attribute__((noinline)) void fn_0042f32c(X86 *RECOMP_CTX c) {
    {   /* 0042f32c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0042f32e LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0042f332 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x12cu));  /* 0042f333 MOV ECX,dword ptr [ESP + 0x12c] */
    {   /* 0042f33a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f33fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x42f33au; recomp_jump(c, 0x42f33fu); return;
}
__attribute__((noinline)) void fn_0042f33f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0042f33f MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0042f343 ADD EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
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
    {   /* 0042f345 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f347u; recomp_jump(c, 0x42f350u); return; }  /* 0042f347 JE 0x42f350 */
    c->eip = 0x42f347u; recomp_jump(c, 0x42f349u); return;
}
__attribute__((noinline)) void fn_0042f349(X86 *RECOMP_CTX c) {
    {   /* 0042f349 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42f34bu; recomp_jump(c, 0x42f2c0u); return;  /* 0042f34b JMP 0x42f2c0 */
}
__attribute__((noinline)) void fn_0042f350(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 0042f350 MOV ECX,dword ptr [ESP + 0x11c] */
    {   /* 0042f357 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f358 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 0042f359 MOV EAX,EBP */
    {   /* 0042f35b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042f35c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042f35d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x42f362u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x42f35du; recomp_jump(c, 0x42f362u); return;
}
__attribute__((noinline)) void fn_0042f362(X86 *RECOMP_CTX c) {
    {   /* 0042f362 ADD ESP,0x110 */
        uint32_t a_ = c->r[4], b_ = 0x110u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042f368 RET 0x8 */
}
__attribute__((noinline)) void fn_0042f370(X86 *RECOMP_CTX c) {
    {   /* 0042f370 SUB ESP,0x214 */
        uint32_t a_ = c->r[4], b_ = 0x214u;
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
    c->r[0] = rd32(0xad3404u);  /* 0042f376 MOV EAX,dword ptr [0xad3404] */
    {   /* 0042f37b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f37c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f37d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f37e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042f37f MOV EDI,ECX */
    wr32((c->r[4] + 0x220u), (uint32_t)(c->r[0]));  /* 0042f381 MOV dword ptr [ESP + 0x220],EAX */
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 0042f388 MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 0042f38b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42f38du; recomp_jump(c, 0x42f398u); return; }  /* 0042f38d JNE 0x42f398 */
    c->eip = 0x42f38du; recomp_jump(c, 0x42f38fu); return;
}
__attribute__((noinline)) void fn_0042f38f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0042f38f MOV EAX,dword ptr [EDI] */
    {   /* 0042f391 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f393 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f395 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x42f398u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f395u; recomp_jump(c, 0x42f398u); return;
}
__attribute__((noinline)) void fn_0042f398(X86 *RECOMP_CTX c) {
    {   /* 0042f398 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f39a XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f39c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 0042f39e MOV EDI,EDI */
    c->eip = 0x42f39eu; recomp_jump(c, 0x42f3a0u); return;
}
__attribute__((noinline)) void fn_0042f3a0(X86 *RECOMP_CTX c) {
    {   /* 0042f3a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0042f3a2 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0042f3a6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f3a7 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0042f3a9 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0042f3ad PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f3ae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 0042f3af MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 0042f3b7 CALL dword ptr [EDI + 0x4] */
        uint32_t t_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x42f3bau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f3b7u; recomp_jump(c, 0x42f3bau); return;
}
__attribute__((noinline)) void fn_0042f3ba(X86 *RECOMP_CTX c) {
    {   /* 0042f3ba ADD ESP,0x14 */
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
    {   /* 0042f3bd ADD EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    {   /* 0042f3bf CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x42f3c2u; recomp_jump(c, 0x42f3ccu); return; }  /* 0042f3c2 JE 0x42f3cc */
    c->eip = 0x42f3c2u; recomp_jump(c, 0x42f3c4u); return;
}
__attribute__((noinline)) void fn_0042f3c4(X86 *RECOMP_CTX c) {
    {   /* 0042f3c4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0042f3c6 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x42f3cau; recomp_jump(c, 0x42f3d0u); return;  /* 0042f3ca JMP 0x42f3d0 */
}
__attribute__((noinline)) void fn_0042f3cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0042f3cc MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x42f3ccu; recomp_jump(c, 0x42f3d0u); return;
}
__attribute__((noinline)) void fn_0042f3d0(X86 *RECOMP_CTX c) {
    {   /* 0042f3d0 CMP EBX,dword ptr [ESP + 0x22c] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[4] + 0x22cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42f3d7u; recomp_jump(c, 0x42f3dfu); return; }  /* 0042f3d7 JBE 0x42f3df */
    c->eip = 0x42f3d7u; recomp_jump(c, 0x42f3d9u); return;
}
__attribute__((noinline)) void fn_0042f3d9(X86 *RECOMP_CTX c) {
    {   /* 0042f3d9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0042f3db MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x42f3dbu; recomp_jump(c, 0x42f3dfu); return;
}
__attribute__((noinline)) void fn_0042f3df(X86 *RECOMP_CTX c) {
    wr16((c->r[4] + c->r[6] * 2u + 0x18u), (uint16_t)((uint16_t)c->r[0]));  /* 0042f3df MOV word ptr [ESP + ESI*0x2 + 0x18],AX */
    {   /* 0042f3e4 INC ESI */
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
    {   /* 0042f3e5 CMP ESI,0x104 */
        uint32_t a_ = c->r[6], b_ = 0x104u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f3ebu; recomp_jump(c, 0x42f3f2u); return; }  /* 0042f3eb JE 0x42f3f2 */
    c->eip = 0x42f3ebu; recomp_jump(c, 0x42f3edu); return;
}
__attribute__((noinline)) void fn_0042f3ed(X86 *RECOMP_CTX c) {
    {   /* 0042f3ed TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42f3f0u; recomp_jump(c, 0x42f3a0u); return; }  /* 0042f3f0 JNE 0x42f3a0 */
    c->eip = 0x42f3f0u; recomp_jump(c, 0x42f3f2u); return;
}
__attribute__((noinline)) void fn_0042f3f2(X86 *RECOMP_CTX c) {
    {   /* 0042f3f2 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f3f4u; recomp_jump(c, 0x42f409u); return; }  /* 0042f3f4 JE 0x42f409 */
    c->eip = 0x42f3f4u; recomp_jump(c, 0x42f3f6u); return;
}
__attribute__((noinline)) void fn_0042f3f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x228u));  /* 0042f3f6 MOV ECX,dword ptr [ESP + 0x228] */
    c->r[0] = (c->r[4] + 0x18u);  /* 0042f3fd LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0042f401 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f402 CALL 0x42f0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f407u);
        recomp_call(c, 0x42f0d0u);
    }
    c->eip = 0x42f402u; recomp_jump(c, 0x42f407u); return;
}
__attribute__((noinline)) void fn_0042f407(X86 *RECOMP_CTX c) {
    c->eip = 0x42f407u; recomp_jump(c, 0x42f41cu); return;  /* 0042f407 JMP 0x42f41c */
}
__attribute__((noinline)) void fn_0042f409(X86 *RECOMP_CTX c) {
    {   /* 0042f409 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0042f40b LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0042f40f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x230u));  /* 0042f410 MOV ECX,dword ptr [ESP + 0x230] */
    {   /* 0042f417 CALL 0x42efd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f41cu);
        recomp_call(c, 0x42efd0u);
    }
    c->eip = 0x42f417u; recomp_jump(c, 0x42f41cu); return;
}
__attribute__((noinline)) void fn_0042f41c(X86 *RECOMP_CTX c) {
    {   /* 0042f41c ADD EBP,ESI */
        uint32_t a_ = c->r[5], b_ = c->r[6];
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
    {   /* 0042f41e CMP word ptr [ESP + 0x10],0x0 */
        uint32_t ad_ = (c->r[4] + 0x10u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f424u; recomp_jump(c, 0x42f42du); return; }  /* 0042f424 JE 0x42f42d */
    c->eip = 0x42f424u; recomp_jump(c, 0x42f426u); return;
}
__attribute__((noinline)) void fn_0042f426(X86 *RECOMP_CTX c) {
    {   /* 0042f426 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42f428u; recomp_jump(c, 0x42f3a0u); return;  /* 0042f428 JMP 0x42f3a0 */
}
__attribute__((noinline)) void fn_0042f42d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x220u));  /* 0042f42d MOV ECX,dword ptr [ESP + 0x220] */
    {   /* 0042f434 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f435 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0042f436 MOV EAX,EBX */
    {   /* 0042f438 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 0042f439 SHR EAX,0x1 */
    {   /* 0042f43b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042f43c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x42f441u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x42f43cu; recomp_jump(c, 0x42f441u); return;
}
__attribute__((noinline)) void fn_0042f441(X86 *RECOMP_CTX c) {
    {   /* 0042f441 ADD ESP,0x214 */
        uint32_t a_ = c->r[4], b_ = 0x214u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042f447 RET 0x8 */
}
__attribute__((noinline)) void fn_0042f450(X86 *RECOMP_CTX c) {
    {   /* 0042f450 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f451 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f452 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f453 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f454 PUSH 0x9f21f4 */
        uint32_t v_ = 0x9f21f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042f459 MOV EDI,ECX */
    {   /* 0042f45b CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f460u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x42f45bu; recomp_jump(c, 0x42f460u); return;
}
__attribute__((noinline)) void fn_0042f460(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0042f460 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0042f464 MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0042f468 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0042f46c MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 0042f470 ADD ESP,0x4 */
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
    {   /* 0042f473 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x42f475u; recomp_jump(c, 0x42f485u); return; }  /* 0042f475 JB 0x42f485 */
    c->eip = 0x42f475u; recomp_jump(c, 0x42f477u); return;
}
__attribute__((noinline)) void fn_0042f477(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0042f477 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 0042f47b ADD ECX,EBX */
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
    {   /* 0042f47d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f47e MOV ECX,ESI */
    {   /* 0042f480 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f485u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x42f480u; recomp_jump(c, 0x42f485u); return;
}
__attribute__((noinline)) void fn_0042f485(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xcu);  /* 0042f485 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0042f489 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f48a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f48b MOV ECX,ESI */
    {   /* 0042f48d CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f492u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x42f48du; recomp_jump(c, 0x42f492u); return;
}
__attribute__((noinline)) void fn_0042f492(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x3cu);  /* 0042f492 LEA EAX,dword ptr [EDI + 0x3c] */
    {   /* 0042f495 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f496 PUSH 0x9f21ec */
        uint32_t v_ = 0x9f21ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f49b CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f4a0u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x42f49bu; recomp_jump(c, 0x42f4a0u); return;
}
__attribute__((noinline)) void fn_0042f4a0(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0042f4a0 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0042f4a4 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0042f4a8 ADD ESP,0x8 */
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
    {   /* 0042f4ab CMP EBX,ECX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0042f4ad MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x42f4b1u; recomp_jump(c, 0x42f4c1u); return; }  /* 0042f4b1 JB 0x42f4c1 */
    c->eip = 0x42f4b1u; recomp_jump(c, 0x42f4b3u); return;
}
__attribute__((noinline)) void fn_0042f4b3(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0042f4b3 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0042f4b7 ADD EDX,EBX */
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
    {   /* 0042f4b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f4ba MOV ECX,ESI */
    {   /* 0042f4bc CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f4c1u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x42f4bcu; recomp_jump(c, 0x42f4c1u); return;
}
__attribute__((noinline)) void fn_0042f4c1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0042f4c1 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0042f4c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f4c6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f4c7 MOV ECX,ESI */
    {   /* 0042f4c9 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f4ceu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x42f4c9u; recomp_jump(c, 0x42f4ceu); return;
}
__attribute__((noinline)) void fn_0042f4ce(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x24u))) & 0xffu);  /* 0042f4ce MOV CL,byte ptr [EDI + 0x24] */
    wr8((c->r[4] + 0x14u), (uint8_t)((uint8_t)c->r[1]));  /* 0042f4d1 MOV byte ptr [ESP + 0x14],CL */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0042f4d5 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0042f4d9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f4da PUSH 0x9f21e4 */
        uint32_t v_ = 0x9f21e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f4df CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f4e4u);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x42f4dfu; recomp_jump(c, 0x42f4e4u); return;
}
__attribute__((noinline)) void fn_0042f4e4(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0042f4e4 MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0042f4e8 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0042f4ec MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 0042f4f0 ADD ESP,0x8 */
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
    {   /* 0042f4f3 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x42f4f5u; recomp_jump(c, 0x42f505u); return; }  /* 0042f4f5 JB 0x42f505 */
    c->eip = 0x42f4f5u; recomp_jump(c, 0x42f4f7u); return;
}
__attribute__((noinline)) void fn_0042f4f7(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0042f4f7 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 0042f4fb ADD ECX,EBX */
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
    {   /* 0042f4fd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f4fe MOV ECX,ESI */
    {   /* 0042f500 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f505u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x42f500u; recomp_jump(c, 0x42f505u); return;
}
__attribute__((noinline)) void fn_0042f505(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 0042f505 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0042f509 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f50a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f50b MOV ECX,ESI */
    {   /* 0042f50d CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f512u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x42f50du; recomp_jump(c, 0x42f512u); return;
}
__attribute__((noinline)) void fn_0042f512(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0042f512 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0042f515 CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x42f518u; recomp_jump(c, 0x42f520u); return; }  /* 0042f518 JNE 0x42f520 */
    c->eip = 0x42f518u; recomp_jump(c, 0x42f51au); return;
}
__attribute__((noinline)) void fn_0042f51a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x148u));  /* 0042f51a MOV EAX,dword ptr [EDI + 0x148] */
    c->eip = 0x42f51au; recomp_jump(c, 0x42f520u); return;
}
__attribute__((noinline)) void fn_0042f520(X86 *RECOMP_CTX c) {
    {   /* 0042f520 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f521 PUSH 0x9f21d8 */
        uint32_t v_ = 0x9f21d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f526 CALL 0x70c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f52bu);
        recomp_call(c, 0x70c260u);
    }
    c->eip = 0x42f526u; recomp_jump(c, 0x42f52bu); return;
}
__attribute__((noinline)) void fn_0042f52b(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0042f52b MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0042f52f MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0042f533 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 0042f537 ADD ESP,0x8 */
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
    {   /* 0042f53a CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x42f53cu; recomp_jump(c, 0x42f54cu); return; }  /* 0042f53c JB 0x42f54c */
    c->eip = 0x42f53cu; recomp_jump(c, 0x42f53eu); return;
}
__attribute__((noinline)) void fn_0042f53e(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0042f53e MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 0042f542 ADD ECX,EBX */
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
    {   /* 0042f544 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f545 MOV ECX,ESI */
    {   /* 0042f547 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f54cu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x42f547u; recomp_jump(c, 0x42f54cu); return;
}
__attribute__((noinline)) void fn_0042f54c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 0042f54c LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0042f550 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f551 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f552 MOV ECX,ESI */
    {   /* 0042f554 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f559u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x42f554u; recomp_jump(c, 0x42f559u); return;
}
__attribute__((noinline)) void fn_0042f559(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0042f559 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0042f55b MOV ECX,EDI */
    {   /* 0042f55d CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x42f560u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f55du; recomp_jump(c, 0x42f560u); return;
}
__attribute__((noinline)) void fn_0042f560(X86 *RECOMP_CTX c) {
    {   /* 0042f560 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f561 PUSH 0x9f21d0 */
        uint32_t v_ = 0x9f21d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f566 CALL 0x70c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f56bu);
        recomp_call(c, 0x70c260u);
    }
    c->eip = 0x42f566u; recomp_jump(c, 0x42f56bu); return;
}
__attribute__((noinline)) void fn_0042f56b(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0042f56b MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0042f56f MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0042f573 ADD ESP,0x8 */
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
    {   /* 0042f576 CMP EBX,ECX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0042f578 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x42f57cu; recomp_jump(c, 0x42f58cu); return; }  /* 0042f57c JB 0x42f58c */
    c->eip = 0x42f57cu; recomp_jump(c, 0x42f57eu); return;
}
__attribute__((noinline)) void fn_0042f57e(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0042f57e MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0042f582 ADD EDX,EBX */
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
    {   /* 0042f584 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f585 MOV ECX,ESI */
    {   /* 0042f587 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f58cu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x42f587u; recomp_jump(c, 0x42f58cu); return;
}
__attribute__((noinline)) void fn_0042f58c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0042f58c LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0042f590 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f591 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f592 MOV ECX,ESI */
    {   /* 0042f594 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f599u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x42f594u; recomp_jump(c, 0x42f599u); return;
}
__attribute__((noinline)) void fn_0042f599(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0042f599 MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 0042f59c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f59d PUSH 0x9f21c4 */
        uint32_t v_ = 0x9f21c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f5a2 CALL 0x70c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f5a7u);
        recomp_call(c, 0x70c260u);
    }
    c->eip = 0x42f5a2u; recomp_jump(c, 0x42f5a7u); return;
}
__attribute__((noinline)) void fn_0042f5a7(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0042f5a7 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0042f5ab MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0042f5af ADD ESP,0x8 */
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
    {   /* 0042f5b2 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0042f5b4 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x42f5b8u; recomp_jump(c, 0x42f5c8u); return; }  /* 0042f5b8 JB 0x42f5c8 */
    c->eip = 0x42f5b8u; recomp_jump(c, 0x42f5bau); return;
}
__attribute__((noinline)) void fn_0042f5ba(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0042f5ba MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0042f5be ADD EAX,EDI */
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
    {   /* 0042f5c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f5c1 MOV ECX,ESI */
    {   /* 0042f5c3 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f5c8u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x42f5c3u; recomp_jump(c, 0x42f5c8u); return;
}
__attribute__((noinline)) void fn_0042f5c8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0042f5c8 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0042f5cc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f5cd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042f5ce MOV ECX,ESI */
    {   /* 0042f5d0 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f5d5u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x42f5d0u; recomp_jump(c, 0x42f5d5u); return;
}
__attribute__((noinline)) void fn_0042f5d5(X86 *RECOMP_CTX c) {
    {   /* 0042f5d5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f5d6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042f5d7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042f5d8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f5d9 RET 0x4 */
}
__attribute__((noinline)) void fn_0042f5e0(X86 *RECOMP_CTX c) {
    {   /* 0042f5e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f5e1 CALL dword ptr [0x9eb068] */
        uint32_t t_ = rd32(0x9eb068u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f5e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f5e1u; recomp_jump(c, 0x42f5e7u); return;
}
__attribute__((noinline)) void fn_0042f5e7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042f5e7 RET */
}
__attribute__((noinline)) void fn_0042f5f0(X86 *RECOMP_CTX c) {
    {   /* 0042f5f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042f5f1 MOV ESI,ECX */
    {   /* 0042f5f3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f5f4 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42f5fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f5f4u; recomp_jump(c, 0x42f5fau); return;
}
__attribute__((noinline)) void fn_0042f5fa(X86 *RECOMP_CTX c) {
    {   /* 0042f5fa CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f600u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f5fau; recomp_jump(c, 0x42f600u); return;
}
__attribute__((noinline)) void fn_0042f600(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042f600 MOV dword ptr [ESI + 0x78],EAX */
    {   /* 0042f603 INC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    {   /* 0042f606 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042f607 RET */
}
__attribute__((noinline)) void fn_0042f610(X86 *RECOMP_CTX c) {
    {   /* 0042f610 DEC dword ptr [ECX + 0x7c] */
        uint32_t ad_ = (c->r[1] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42f613u; recomp_jump(c, 0x42f61cu); return; }  /* 0042f613 JNE 0x42f61c */
    c->eip = 0x42f613u; recomp_jump(c, 0x42f615u); return;
}
__attribute__((noinline)) void fn_0042f615(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x78u), (uint32_t)(0x0u));  /* 0042f615 MOV dword ptr [ECX + 0x78],0x0 */
    c->eip = 0x42f615u; recomp_jump(c, 0x42f61cu); return;
}
__attribute__((noinline)) void fn_0042f61c(X86 *RECOMP_CTX c) {
    {   /* 0042f61c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f61d CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f623u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f61du; recomp_jump(c, 0x42f623u); return;
}
__attribute__((noinline)) void fn_0042f623(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042f623 RET */
}
__attribute__((noinline)) void fn_0042f630(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x114u));  /* 0042f630 MOV EDX,dword ptr [ECX + 0x114] */
    {   /* 0042f636 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f638 CMP EDX,0x3 */
        uint32_t a_ = c->r[2], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042f63b SETE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042f63e RET */
}
__attribute__((noinline)) void fn_0042f640(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x114u));  /* 0042f640 MOV EDX,dword ptr [ECX + 0x114] */
    {   /* 0042f646 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f648 CMP EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0042f64b SETE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042f64e RET */
}
__attribute__((noinline)) void fn_0042f650(X86 *RECOMP_CTX c) {
    {   /* 0042f650 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f651 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042f652 MOV EDI,ECX */
    c->r[6] = (c->r[7] + 0x80u);  /* 0042f654 LEA ESI,dword ptr [EDI + 0x80] */
    {   /* 0042f65a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f65b CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42f661u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f65bu; recomp_jump(c, 0x42f661u); return;
}
__attribute__((noinline)) void fn_0042f661(X86 *RECOMP_CTX c) {
    {   /* 0042f661 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f667u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f661u; recomp_jump(c, 0x42f667u); return;
}
__attribute__((noinline)) void fn_0042f667(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x7cu));  /* 0042f667 MOV EDX,dword ptr [ESI + 0x7c] */
    {   /* 0042f66a INC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042f66b MOV dword ptr [ESI + 0x78],EAX */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[2]));  /* 0042f66e MOV dword ptr [ESI + 0x7c],EDX */
    c->r[0] = rd32((c->r[7] + 0x114u));  /* 0042f671 MOV EAX,dword ptr [EDI + 0x114] */
    {   /* 0042f677 CMP EAX,0x6 */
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
    if (c->eflags_zf) { c->eip = 0x42f67au; recomp_jump(c, 0x42f686u); return; }  /* 0042f67a JE 0x42f686 */
    c->eip = 0x42f67au; recomp_jump(c, 0x42f67cu); return;
}
__attribute__((noinline)) void fn_0042f67c(X86 *RECOMP_CTX c) {
    {   /* 0042f67c CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42f67fu; recomp_jump(c, 0x42f6a8u); return; }  /* 0042f67f JNE 0x42f6a8 */
    c->eip = 0x42f67fu; recomp_jump(c, 0x42f681u); return;
}
__attribute__((noinline)) void fn_0042f681(X86 *RECOMP_CTX c) {
    {   /* 0042f681 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x42f684u; recomp_jump(c, 0x42f69eu); return; }  /* 0042f684 JNE 0x42f69e */
    c->eip = 0x42f684u; recomp_jump(c, 0x42f686u); return;
}
__attribute__((noinline)) void fn_0042f686(X86 *RECOMP_CTX c) {
    {   /* 0042f686 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0x9eb0dcu);  /* 0042f687 MOV EBX,dword ptr [0x9eb0dc] */
    c->r[1] = c->r[1];  /* 0042f68d LEA ECX,dword ptr [ECX] */
    c->eip = 0x42f68du; recomp_jump(c, 0x42f690u); return;
}
__attribute__((noinline)) void fn_0042f690(X86 *RECOMP_CTX c) {
    {   /* 0042f690 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f692 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x42f694u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f692u; recomp_jump(c, 0x42f694u); return;
}
__attribute__((noinline)) void fn_0042f694(X86 *RECOMP_CTX c) {
    {   /* 0042f694 CMP dword ptr [EDI + 0x114],0x6 */
        uint32_t ad_ = (c->r[7] + 0x114u);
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
    if (c->eflags_zf) { c->eip = 0x42f69bu; recomp_jump(c, 0x42f690u); return; }  /* 0042f69b JE 0x42f690 */
    c->eip = 0x42f69bu; recomp_jump(c, 0x42f69du); return;
}
__attribute__((noinline)) void fn_0042f69d(X86 *RECOMP_CTX c) {
    {   /* 0042f69d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x42f69du; recomp_jump(c, 0x42f69eu); return;
}
__attribute__((noinline)) void fn_0042f69e(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x114u), (uint32_t)(0x3u));  /* 0042f69e MOV dword ptr [EDI + 0x114],0x3 */
    c->eip = 0x42f69eu; recomp_jump(c, 0x42f6a8u); return;
}
__attribute__((noinline)) void fn_0042f6a8(X86 *RECOMP_CTX c) {
    {   /* 0042f6a8 DEC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42f6abu; recomp_jump(c, 0x42f6b4u); return; }  /* 0042f6ab JNE 0x42f6b4 */
    c->eip = 0x42f6abu; recomp_jump(c, 0x42f6adu); return;
}
__attribute__((noinline)) void fn_0042f6ad(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 0042f6ad MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x42f6adu; recomp_jump(c, 0x42f6b4u); return;
}
__attribute__((noinline)) void fn_0042f6b4(X86 *RECOMP_CTX c) {
    {   /* 0042f6b4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f6b5 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f6bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f6b5u; recomp_jump(c, 0x42f6bbu); return;
}
__attribute__((noinline)) void fn_0042f6bb(X86 *RECOMP_CTX c) {
    {   /* 0042f6bb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f6bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042f6bd RET */
}
__attribute__((noinline)) void fn_0042f6d0(X86 *RECOMP_CTX c) {
    {   /* 0042f6d0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f6d2 PUSH 0x975cd8 */
        uint32_t v_ = 0x975cd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0042f6d7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0042f6dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0042f6de MOV dword ptr FS:[0x0],ESP */
    {   /* 0042f6e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f6e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042f6e7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0042f6e9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0x9f2280u));  /* 0042f6ed MOV dword ptr [ESI],0x9f2280 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0042f6f3 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0042f6fb CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f700u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x42f6fbu; recomp_jump(c, 0x42f700u); return;
}
__attribute__((noinline)) void fn_0042f700(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0042f700 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0x9f2270u));  /* 0042f704 MOV dword ptr [ESI],0x9f2270 */
    {   /* 0042f70a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042f70b MOV dword ptr FS:[0x0],ECX */
    {   /* 0042f712 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042f715 RET */
}
__attribute__((noinline)) void fn_0042f720(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0042f720 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0042f724 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0042f728 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0042f72c MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0042f72f MOV dword ptr [EAX + 0x8],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0042f732 RET 0xc */
}
__attribute__((noinline)) void fn_0042f750(X86 *RECOMP_CTX c) {
    {   /* 0042f750 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f755 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042f756 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9f2270u));  /* 0042f758 MOV dword ptr [ESI],0x9f2270 */
    if (c->eflags_zf) { c->eip = 0x42f75eu; recomp_jump(c, 0x42f769u); return; }  /* 0042f75e JE 0x42f769 */
    c->eip = 0x42f75eu; recomp_jump(c, 0x42f760u); return;
}
__attribute__((noinline)) void fn_0042f760(X86 *RECOMP_CTX c) {
    {   /* 0042f760 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f761 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f766u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42f761u; recomp_jump(c, 0x42f766u); return;
}
__attribute__((noinline)) void fn_0042f766(X86 *RECOMP_CTX c) {
    {   /* 0042f766 ADD ESP,0x4 */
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
    c->eip = 0x42f766u; recomp_jump(c, 0x42f769u); return;
}
__attribute__((noinline)) void fn_0042f769(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0042f769 MOV EAX,ESI */
    {   /* 0042f76b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f76c RET 0x4 */
}
__attribute__((noinline)) void fn_0042f770(X86 *RECOMP_CTX c) {
    {   /* 0042f770 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f775 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042f776 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9f22d0u));  /* 0042f778 MOV dword ptr [ESI],0x9f22d0 */
    if (c->eflags_zf) { c->eip = 0x42f77eu; recomp_jump(c, 0x42f789u); return; }  /* 0042f77e JE 0x42f789 */
    c->eip = 0x42f77eu; recomp_jump(c, 0x42f780u); return;
}
__attribute__((noinline)) void fn_0042f780(X86 *RECOMP_CTX c) {
    {   /* 0042f780 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f781 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f786u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42f781u; recomp_jump(c, 0x42f786u); return;
}
__attribute__((noinline)) void fn_0042f786(X86 *RECOMP_CTX c) {
    {   /* 0042f786 ADD ESP,0x4 */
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
    c->eip = 0x42f786u; recomp_jump(c, 0x42f789u); return;
}
__attribute__((noinline)) void fn_0042f789(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0042f789 MOV EAX,ESI */
    {   /* 0042f78b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f78c RET 0x4 */
}
__attribute__((noinline)) void fn_0042f790(X86 *RECOMP_CTX c) {
    {   /* 0042f790 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f791 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042f792 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x28u));  /* 0042f794 MOV EAX,dword ptr [EDI + 0x28] */
    {   /* 0042f797 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f798 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f79du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42f798u; recomp_jump(c, 0x42f79du); return;
}
__attribute__((noinline)) void fn_0042f79d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0042f79d MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0042f7a1 ADD ESP,0x4 */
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
    {   /* 0042f7a4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f7a6u; recomp_jump(c, 0x42f808u); return; }  /* 0042f7a6 JE 0x42f808 */
    c->eip = 0x42f7a6u; recomp_jump(c, 0x42f7a8u); return;
}
__attribute__((noinline)) void fn_0042f7a8(X86 *RECOMP_CTX c) {
    {   /* 0042f7a8 CMP byte ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
        uint32_t a_ = rd8(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f7abu; recomp_jump(c, 0x42f808u); return; }  /* 0042f7ab JE 0x42f808 */
    c->eip = 0x42f7abu; recomp_jump(c, 0x42f7adu); return;
}
__attribute__((noinline)) void fn_0042f7ad(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0042f7ad MOV EAX,EBX */
    c->r[2] = (c->r[0] + 0x1u);  /* 0042f7af LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x42f7afu; recomp_jump(c, 0x42f7b2u); return;
}
__attribute__((noinline)) void fn_0042f7b2(X86 *RECOMP_CTX c) {
L_0042f7b2: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0042f7b2 MOV CL,byte ptr [EAX] */
    {   /* 0042f7b4 INC EAX */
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
    {   /* 0042f7b5 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0042f7b2u); }  /* 0042f7b7 JNE 0x42f7b2 */
    c->eip = 0x42f7b7u; recomp_jump(c, 0x42f7b9u); return;
}
__attribute__((noinline)) void fn_0042f7b9(X86 *RECOMP_CTX c) {
    {   /* 0042f7b9 SUB EAX,EDX */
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
    {   /* 0042f7bb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0042f7bc MOV ESI,EAX */
    c->r[1] = (c->r[6] + 0x1u);  /* 0042f7be LEA ECX,dword ptr [ESI + 0x1] */
    {   /* 0042f7c1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f7c2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f7c7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x42f7c2u; recomp_jump(c, 0x42f7c7u); return;
}
__attribute__((noinline)) void fn_0042f7c7(X86 *RECOMP_CTX c) {
    {   /* 0042f7c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f7c8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f7c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x28u), (uint32_t)(c->r[0]));  /* 0042f7ca MOV dword ptr [EDI + 0x28],EAX */
    {   /* 0042f7cd CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f7d2u);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x42f7cdu; recomp_jump(c, 0x42f7d2u); return;
}
__attribute__((noinline)) void fn_0042f7d2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x28u));  /* 0042f7d2 MOV EDX,dword ptr [EDI + 0x28] */
    {   /* 0042f7d5 ADD ESP,0x10 */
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
    wr8((c->r[6] + c->r[2]), (uint8_t)(0x0u));  /* 0042f7d8 MOV byte ptr [ESI + EDX*0x1],0x0 */
    {   /* 0042f7dc CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f7df POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42f7e0u; recomp_jump(c, 0x42f7f7u); return; }  /* 0042f7e0 JBE 0x42f7f7 */
    c->eip = 0x42f7e0u; recomp_jump(c, 0x42f7e2u); return;
}
__attribute__((noinline)) void fn_0042f7e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x28u));  /* 0042f7e2 MOV EAX,dword ptr [EDI + 0x28] */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0042f7e5 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0042f7e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f7e9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f7ea CALL 0x6f8710 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f7efu);
        recomp_call(c, 0x6f8710u);
    }
    c->eip = 0x42f7eau; recomp_jump(c, 0x42f7efu); return;
}
__attribute__((noinline)) void fn_0042f7ef(X86 *RECOMP_CTX c) {
    {   /* 0042f7ef ADD ESP,0x8 */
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
    {   /* 0042f7f2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f7f3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f7f4 RET 0x4 */
}
__attribute__((noinline)) void fn_0042f7f7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0042f7f7 MOV EDX,dword ptr [EDI + 0x4] */
    {   /* 0042f7fa PUSH 0x9f22dc */
        uint32_t v_ = 0x9f22dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f7ff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f800 CALL 0x6f8710 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f805u);
        recomp_call(c, 0x6f8710u);
    }
    c->eip = 0x42f800u; recomp_jump(c, 0x42f805u); return;
}
__attribute__((noinline)) void fn_0042f805(X86 *RECOMP_CTX c) {
    {   /* 0042f805 ADD ESP,0x8 */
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
    c->eip = 0x42f805u; recomp_jump(c, 0x42f808u); return;
}
__attribute__((noinline)) void fn_0042f808(X86 *RECOMP_CTX c) {
    {   /* 0042f808 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f809 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f80a RET 0x4 */
}
__attribute__((noinline)) void fn_0042f810(X86 *RECOMP_CTX c) {
    {   /* 0042f810 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042f811 MOV ESI,ECX */
    {   /* 0042f813 CALL 0x42f830 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f818u);
        recomp_call(c, 0x42f830u);
    }
    c->eip = 0x42f813u; recomp_jump(c, 0x42f818u); return;
}
__attribute__((noinline)) void fn_0042f818(X86 *RECOMP_CTX c) {
    {   /* 0042f818 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f81du; recomp_jump(c, 0x42f828u); return; }  /* 0042f81d JE 0x42f828 */
    c->eip = 0x42f81du; recomp_jump(c, 0x42f81fu); return;
}
__attribute__((noinline)) void fn_0042f81f(X86 *RECOMP_CTX c) {
    {   /* 0042f81f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f820 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f825u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42f820u; recomp_jump(c, 0x42f825u); return;
}
__attribute__((noinline)) void fn_0042f825(X86 *RECOMP_CTX c) {
    {   /* 0042f825 ADD ESP,0x4 */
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
    c->eip = 0x42f825u; recomp_jump(c, 0x42f828u); return;
}
__attribute__((noinline)) void fn_0042f828(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0042f828 MOV EAX,ESI */
    {   /* 0042f82a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f82b RET 0x4 */
}
__attribute__((noinline)) void fn_0042f830(X86 *RECOMP_CTX c) {
    c->eip = 0x42f830u; recomp_jump(c, 0x70c5d0u); return;  /* 0042f830 JMP 0x70c5d0 */
}
__attribute__((noinline)) void fn_0042f840(X86 *RECOMP_CTX c) {
    {   /* 0042f840 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f841 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042f842 MOV EDI,ECX */
    c->r[6] = (c->r[7] + 0x100u);  /* 0042f844 LEA ESI,dword ptr [EDI + 0x100] */
    {   /* 0042f84a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f84b CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42f851u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f84bu; recomp_jump(c, 0x42f851u); return;
}
__attribute__((noinline)) void fn_0042f851(X86 *RECOMP_CTX c) {
    {   /* 0042f851 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f857u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f851u; recomp_jump(c, 0x42f857u); return;
}
__attribute__((noinline)) void fn_0042f857(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x7cu));  /* 0042f857 MOV EDX,dword ptr [ESI + 0x7c] */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042f85a MOV dword ptr [ESI + 0x78],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0042f85d MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0042f861 INC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f862 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[2]));  /* 0042f864 MOV dword ptr [ESI + 0x7c],EDX */
    if (c->eflags_zf) { c->eip = 0x42f867u; recomp_jump(c, 0x42f87au); return; }  /* 0042f867 JE 0x42f87a */
    c->eip = 0x42f867u; recomp_jump(c, 0x42f869u); return;
}
__attribute__((noinline)) void fn_0042f869(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042f869 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0042f86d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f86e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0xa4u);  /* 0042f86f LEA ECX,dword ptr [EDI + 0xa4] */
    {   /* 0042f875 CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f87au);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x42f875u; recomp_jump(c, 0x42f87au); return;
}
__attribute__((noinline)) void fn_0042f87a(X86 *RECOMP_CTX c) {
    {   /* 0042f87a DEC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42f87du; recomp_jump(c, 0x42f886u); return; }  /* 0042f87d JNE 0x42f886 */
    c->eip = 0x42f87du; recomp_jump(c, 0x42f87fu); return;
}
__attribute__((noinline)) void fn_0042f87f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 0042f87f MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x42f87fu; recomp_jump(c, 0x42f886u); return;
}
__attribute__((noinline)) void fn_0042f886(X86 *RECOMP_CTX c) {
    {   /* 0042f886 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f887 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f88du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f887u; recomp_jump(c, 0x42f88du); return;
}
__attribute__((noinline)) void fn_0042f88d(X86 *RECOMP_CTX c) {
    {   /* 0042f88d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f88e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042f88f RET 0x8 */
}
__attribute__((noinline)) void fn_0042f8a0(X86 *RECOMP_CTX c) {
    {   /* 0042f8a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f8a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042f8a2 MOV EDI,ECX */
    c->r[6] = (c->r[7] + 0x100u);  /* 0042f8a4 LEA ESI,dword ptr [EDI + 0x100] */
    {   /* 0042f8aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f8ab CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42f8b1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f8abu; recomp_jump(c, 0x42f8b1u); return;
}
__attribute__((noinline)) void fn_0042f8b1(X86 *RECOMP_CTX c) {
    {   /* 0042f8b1 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f8b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f8b1u; recomp_jump(c, 0x42f8b7u); return;
}
__attribute__((noinline)) void fn_0042f8b7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x7cu));  /* 0042f8b7 MOV EDX,dword ptr [ESI + 0x7c] */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042f8ba MOV dword ptr [ESI + 0x78],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0042f8bd MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0042f8c1 INC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f8c2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[2]));  /* 0042f8c4 MOV dword ptr [ESI + 0x7c],EDX */
    if (c->eflags_zf) { c->eip = 0x42f8c7u; recomp_jump(c, 0x42f8d5u); return; }  /* 0042f8c7 JE 0x42f8d5 */
    c->eip = 0x42f8c7u; recomp_jump(c, 0x42f8c9u); return;
}
__attribute__((noinline)) void fn_0042f8c9(X86 *RECOMP_CTX c) {
    {   /* 0042f8c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0xa4u);  /* 0042f8ca LEA ECX,dword ptr [EDI + 0xa4] */
    {   /* 0042f8d0 CALL 0x6e2f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f8d5u);
        recomp_call(c, 0x6e2f60u);
    }
    c->eip = 0x42f8d0u; recomp_jump(c, 0x42f8d5u); return;
}
__attribute__((noinline)) void fn_0042f8d5(X86 *RECOMP_CTX c) {
    {   /* 0042f8d5 DEC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42f8d8u; recomp_jump(c, 0x42f8e1u); return; }  /* 0042f8d8 JNE 0x42f8e1 */
    c->eip = 0x42f8d8u; recomp_jump(c, 0x42f8dau); return;
}
__attribute__((noinline)) void fn_0042f8da(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 0042f8da MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x42f8dau; recomp_jump(c, 0x42f8e1u); return;
}
__attribute__((noinline)) void fn_0042f8e1(X86 *RECOMP_CTX c) {
    {   /* 0042f8e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f8e2 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f8e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f8e2u; recomp_jump(c, 0x42f8e8u); return;
}
__attribute__((noinline)) void fn_0042f8e8(X86 *RECOMP_CTX c) {
    {   /* 0042f8e8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f8e9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042f8ea RET 0x4 */
}
__attribute__((noinline)) void fn_0042f8f0(X86 *RECOMP_CTX c) {
    {   /* 0042f8f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0042f8f1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0042f8f5 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f8f7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042f8f8 MOV EDI,ECX */
    if (!c->eflags_zf) { c->eip = 0x42f8fau; recomp_jump(c, 0x42f903u); return; }  /* 0042f8fa JNE 0x42f903 */
    c->eip = 0x42f8fau; recomp_jump(c, 0x42f8fcu); return;
}
__attribute__((noinline)) void fn_0042f8fc(X86 *RECOMP_CTX c) {
    {   /* 0042f8fc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042f8fd XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f8ff POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042f900 RET 0x8 */
}
__attribute__((noinline)) void fn_0042f903(X86 *RECOMP_CTX c) {
    {   /* 0042f903 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[7] + 0x100u);  /* 0042f904 LEA ESI,dword ptr [EDI + 0x100] */
    {   /* 0042f90a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f90b CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42f911u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f90bu; recomp_jump(c, 0x42f911u); return;
}
__attribute__((noinline)) void fn_0042f911(X86 *RECOMP_CTX c) {
    {   /* 0042f911 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f917u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f911u; recomp_jump(c, 0x42f917u); return;
}
__attribute__((noinline)) void fn_0042f917(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042f917 MOV dword ptr [ESI + 0x78],EAX */
    {   /* 0042f91a INC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0042f91d MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0042f921 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f922 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0xa4u);  /* 0042f923 LEA ECX,dword ptr [EDI + 0xa4] */
    {   /* 0042f929 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f92eu);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x42f929u; recomp_jump(c, 0x42f92eu); return;
}
__attribute__((noinline)) void fn_0042f92e(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0042f92e MOV BL,AL */
    {   /* 0042f930 DEC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42f933u; recomp_jump(c, 0x42f93cu); return; }  /* 0042f933 JNE 0x42f93c */
    c->eip = 0x42f933u; recomp_jump(c, 0x42f935u); return;
}
__attribute__((noinline)) void fn_0042f935(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 0042f935 MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x42f935u; recomp_jump(c, 0x42f93cu); return;
}
__attribute__((noinline)) void fn_0042f93c(X86 *RECOMP_CTX c) {
    {   /* 0042f93c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f93d CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f943u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f93du; recomp_jump(c, 0x42f943u); return;
}
__attribute__((noinline)) void fn_0042f943(X86 *RECOMP_CTX c) {
    {   /* 0042f943 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042f944 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0042f945 MOV AL,BL */
    {   /* 0042f947 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042f948 RET 0x8 */
}
__attribute__((noinline)) void fn_0042f950(X86 *RECOMP_CTX c) {
    {   /* 0042f950 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f951 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f952 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042f953 MOV ESI,ECX */
    {   /* 0042f955 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x100u);  /* 0042f956 LEA EBP,dword ptr [ESI + 0x100] */
    {   /* 0042f95c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042f95d CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42f963u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f95du; recomp_jump(c, 0x42f963u); return;
}
__attribute__((noinline)) void fn_0042f963(X86 *RECOMP_CTX c) {
    {   /* 0042f963 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42f969u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f963u; recomp_jump(c, 0x42f969u); return;
}
__attribute__((noinline)) void fn_0042f969(X86 *RECOMP_CTX c) {
    {   /* 0042f969 INC dword ptr [EBP + 0x7c] */
        uint32_t ad_ = (c->r[5] + 0x7cu);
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
    wr32((c->r[5] + 0x78u), (uint32_t)(c->r[0]));  /* 0042f96c MOV dword ptr [EBP + 0x78],EAX */
    c->r[1] = rd32((c->r[6] + 0xa8u));  /* 0042f96f MOV ECX,dword ptr [ESI + 0xa8] */
    c->r[7] = (c->r[6] + 0xa4u);  /* 0042f975 LEA EDI,dword ptr [ESI + 0xa4] */
    {   /* 0042f97b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042f97d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42f97fu; recomp_jump(c, 0x42f993u); return; }  /* 0042f97f JBE 0x42f993 */
    c->eip = 0x42f97fu; recomp_jump(c, 0x42f981u); return;
}
__attribute__((noinline)) void fn_0042f981(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0042f981 MOV ESI,dword ptr [EDI + 0x8] */
    c->r[2] = c->r[6];  /* 0042f984 MOV EDX,ESI */
    c->eip = 0x42f984u; recomp_jump(c, 0x42f986u); return;
}
__attribute__((noinline)) void fn_0042f986(X86 *RECOMP_CTX c) {
    {   /* 0042f986 CMP dword ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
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
    if (!c->eflags_zf) { c->eip = 0x42f989u; recomp_jump(c, 0x42f9adu); return; }  /* 0042f989 JNE 0x42f9ad */
    c->eip = 0x42f989u; recomp_jump(c, 0x42f98bu); return;
}
__attribute__((noinline)) void fn_0042f98b(X86 *RECOMP_CTX c) {
    {   /* 0042f98b INC EAX */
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
    {   /* 0042f98c ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 0042f98f CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x42f991u; recomp_jump(c, 0x42f986u); return; }  /* 0042f991 JB 0x42f986 */
    c->eip = 0x42f991u; recomp_jump(c, 0x42f993u); return;
}
__attribute__((noinline)) void fn_0042f993(X86 *RECOMP_CTX c) {
    {   /* 0042f993 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42f993u; recomp_jump(c, 0x42f995u); return;
}
__attribute__((noinline)) void fn_0042f995(X86 *RECOMP_CTX c) {
    {   /* 0042f995 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0042f997 MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x42f999u; recomp_jump(c, 0x42f9f0u); return; }  /* 0042f999 JE 0x42f9f0 */
    c->eip = 0x42f999u; recomp_jump(c, 0x42f99bu); return;
}
__attribute__((noinline)) void fn_0042f99b(X86 *RECOMP_CTX c) {
    c->eip = 0x42f99bu; recomp_jump(c, 0x42f9a0u); return;  /* 0042f99b JMP 0x42f9a0 */
}
__attribute__((noinline)) void fn_0042f9a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042f9a0 MOV EAX,dword ptr [ESI] */
    {   /* 0042f9a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[6] + 0x8u));  /* 0042f9a4 MOV EBX,dword ptr [ESI + 0x8] */
    if (c->eflags_zf) { c->eip = 0x42f9a7u; recomp_jump(c, 0x42f9b2u); return; }  /* 0042f9a7 JE 0x42f9b2 */
    c->eip = 0x42f9a7u; recomp_jump(c, 0x42f9a9u); return;
}
__attribute__((noinline)) void fn_0042f9a9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0042f9a9 MOV ESI,EAX */
    c->eip = 0x42f9abu; recomp_jump(c, 0x42f9e0u); return;  /* 0042f9ab JMP 0x42f9e0 */
}
__attribute__((noinline)) void fn_0042f9ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 0042f9ad MOV EAX,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x42f9b0u; recomp_jump(c, 0x42f995u); return;  /* 0042f9b0 JMP 0x42f995 */
}
__attribute__((noinline)) void fn_0042f9b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0042f9b2 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[7]);  /* 0042f9b5 MOV EAX,dword ptr [EDI] */
    {   /* 0042f9b7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0042f9b8 MOV ECX,EDI */
    {   /* 0042f9ba CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x42f9bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f9bau; recomp_jump(c, 0x42f9bdu); return;
}
__attribute__((noinline)) void fn_0042f9bd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0042f9bd MOV EDX,dword ptr [EDI + 0x4] */
    {   /* 0042f9c0 INC EAX */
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
    {   /* 0042f9c1 CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x42f9c3u; recomp_jump(c, 0x42f9deu); return; }  /* 0042f9c3 JAE 0x42f9de */
    c->eip = 0x42f9c3u; recomp_jump(c, 0x42f9c5u); return;
}
__attribute__((noinline)) void fn_0042f9c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0042f9c5 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[1] = (c->r[1] + c->r[0] * 4u);  /* 0042f9c8 LEA ECX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x42f9cbu; recomp_jump(c, 0x42f9d0u); return;  /* 0042f9cb JMP 0x42f9d0 */
}
__attribute__((noinline)) void fn_0042f9d0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 0042f9d0 MOV ESI,dword ptr [ECX] */
    {   /* 0042f9d2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42f9d4u; recomp_jump(c, 0x42f9e0u); return; }  /* 0042f9d4 JNE 0x42f9e0 */
    c->eip = 0x42f9d4u; recomp_jump(c, 0x42f9d6u); return;
}
__attribute__((noinline)) void fn_0042f9d6(X86 *RECOMP_CTX c) {
    {   /* 0042f9d6 INC EAX */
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
    {   /* 0042f9d7 ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    {   /* 0042f9da CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x42f9dcu; recomp_jump(c, 0x42f9d0u); return; }  /* 0042f9dc JB 0x42f9d0 */
    c->eip = 0x42f9dcu; recomp_jump(c, 0x42f9deu); return;
}
__attribute__((noinline)) void fn_0042f9de(X86 *RECOMP_CTX c) {
    {   /* 0042f9de XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42f9deu; recomp_jump(c, 0x42f9e0u); return;
}
__attribute__((noinline)) void fn_0042f9e0(X86 *RECOMP_CTX c) {
    {   /* 0042f9e0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42f9e2u; recomp_jump(c, 0x42f9ecu); return; }  /* 0042f9e2 JE 0x42f9ec */
    c->eip = 0x42f9e2u; recomp_jump(c, 0x42f9e4u); return;
}
__attribute__((noinline)) void fn_0042f9e4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0042f9e4 MOV EDX,dword ptr [EBX] */
    {   /* 0042f9e6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0042f9e8 MOV ECX,EBX */
    {   /* 0042f9ea CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x42f9ecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42f9eau; recomp_jump(c, 0x42f9ecu); return;
}
__attribute__((noinline)) void fn_0042f9ec(X86 *RECOMP_CTX c) {
    {   /* 0042f9ec TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42f9eeu; recomp_jump(c, 0x42f9a0u); return; }  /* 0042f9ee JNE 0x42f9a0 */
    c->eip = 0x42f9eeu; recomp_jump(c, 0x42f9f0u); return;
}
__attribute__((noinline)) void fn_0042f9f0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0042f9f0 MOV ECX,EDI */
    {   /* 0042f9f2 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42f9f7u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x42f9f2u; recomp_jump(c, 0x42f9f7u); return;
}
__attribute__((noinline)) void fn_0042f9f7(X86 *RECOMP_CTX c) {
    {   /* 0042f9f7 DEC dword ptr [EBP + 0x7c] */
        uint32_t ad_ = (c->r[5] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42f9fau; recomp_jump(c, 0x42fa03u); return; }  /* 0042f9fa JNE 0x42fa03 */
    c->eip = 0x42f9fau; recomp_jump(c, 0x42f9fcu); return;
}
__attribute__((noinline)) void fn_0042f9fc(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x78u), (uint32_t)(0x0u));  /* 0042f9fc MOV dword ptr [EBP + 0x78],0x0 */
    c->eip = 0x42f9fcu; recomp_jump(c, 0x42fa03u); return;
}
__attribute__((noinline)) void fn_0042fa03(X86 *RECOMP_CTX c) {
    {   /* 0042fa03 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fa04 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fa0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fa04u; recomp_jump(c, 0x42fa0au); return;
}
__attribute__((noinline)) void fn_0042fa0a(X86 *RECOMP_CTX c) {
    {   /* 0042fa0a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042fa0b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042fa0c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042fa0d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042fa0e RET */
}
__attribute__((noinline)) void fn_0042fa10(X86 *RECOMP_CTX c) {
    {   /* 0042fa10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0042fa11 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0042fa15 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0042fa16 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 0042fa1a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fa1b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fa1c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042fa1d MOV EDI,ECX */
    {   /* 0042fa1f CALL 0x42f8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fa24u);
        recomp_call(c, 0x42f8f0u);
    }
    c->eip = 0x42fa1fu; recomp_jump(c, 0x42fa24u); return;
}
__attribute__((noinline)) void fn_0042fa24(X86 *RECOMP_CTX c) {
    {   /* 0042fa24 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fa26u; recomp_jump(c, 0x42faabu); return; }  /* 0042fa26 JE 0x42faab */
    c->eip = 0x42fa26u; recomp_jump(c, 0x42fa2cu); return;
}
__attribute__((noinline)) void fn_0042fa2c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 0042fa2c MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 0042fa30 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fa32u; recomp_jump(c, 0x42faabu); return; }  /* 0042fa32 JE 0x42faab */
    c->eip = 0x42fa32u; recomp_jump(c, 0x42fa34u); return;
}
__attribute__((noinline)) void fn_0042fa34(X86 *RECOMP_CTX c) {
    {   /* 0042fa34 CMP dword ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    if (!c->eflags_zf) { c->eip = 0x42fa38u; recomp_jump(c, 0x42faabu); return; }  /* 0042fa38 JNE 0x42faab */
    c->eip = 0x42fa38u; recomp_jump(c, 0x42fa3au); return;
}
__attribute__((noinline)) void fn_0042fa3a(X86 *RECOMP_CTX c) {
    {   /* 0042fa3a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x42fa3bu; recomp_jump(c, 0x42fa41u); return;  /* 0042fa3b JMP 0x42fa41 */
}
__attribute__((noinline)) void fn_0042fa3d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0042fa3d MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x42fa3du; recomp_jump(c, 0x42fa41u); return;
}
__attribute__((noinline)) void fn_0042fa41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0042fa41 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[0] + 0x114u));  /* 0042fa45 MOV EAX,dword ptr [EAX + 0x114] */
    {   /* 0042fa4b CMP EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x42fa4eu; recomp_jump(c, 0x42fa55u); return; }  /* 0042fa4e JE 0x42fa55 */
    c->eip = 0x42fa4eu; recomp_jump(c, 0x42fa50u); return;
}
__attribute__((noinline)) void fn_0042fa50(X86 *RECOMP_CTX c) {
    {   /* 0042fa50 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x42fa53u; recomp_jump(c, 0x42faaau); return; }  /* 0042fa53 JNE 0x42faaa */
    c->eip = 0x42fa53u; recomp_jump(c, 0x42fa55u); return;
}
__attribute__((noinline)) void fn_0042fa55(X86 *RECOMP_CTX c) {
    {   /* 0042fa55 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fa57 CALL dword ptr [0x9eb0dc] */
        uint32_t t_ = rd32(0x9eb0dcu);
        c->r[4] -= 4; wr32(c->r[4], 0x42fa5du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fa57u; recomp_jump(c, 0x42fa5du); return;
}
__attribute__((noinline)) void fn_0042fa5d(X86 *RECOMP_CTX c) {
    {   /* 0042fa5d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fa5fu; recomp_jump(c, 0x42faaau); return; }  /* 0042fa5f JE 0x42faaa */
    c->eip = 0x42fa5fu; recomp_jump(c, 0x42fa61u); return;
}
__attribute__((noinline)) void fn_0042fa61(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x100u);  /* 0042fa61 LEA ESI,dword ptr [EDI + 0x100] */
    {   /* 0042fa67 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fa68 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42fa6eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fa68u; recomp_jump(c, 0x42fa6eu); return;
}
__attribute__((noinline)) void fn_0042fa6e(X86 *RECOMP_CTX c) {
    {   /* 0042fa6e CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fa74u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fa6eu; recomp_jump(c, 0x42fa74u); return;
}
__attribute__((noinline)) void fn_0042fa74(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042fa74 MOV dword ptr [ESI + 0x78],EAX */
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 0042fa77 MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 0042fa7a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fa7b INC EAX */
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
    {   /* 0042fa7c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0xa4u);  /* 0042fa7d LEA ECX,dword ptr [EDI + 0xa4] */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[0]));  /* 0042fa83 MOV dword ptr [ESI + 0x7c],EAX */
    {   /* 0042fa86 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fa8bu);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x42fa86u; recomp_jump(c, 0x42fa8bu); return;
}
__attribute__((noinline)) void fn_0042fa8b(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0042fa8b MOV BL,AL */
    {   /* 0042fa8d DEC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42fa90u; recomp_jump(c, 0x42fa99u); return; }  /* 0042fa90 JNE 0x42fa99 */
    c->eip = 0x42fa90u; recomp_jump(c, 0x42fa92u); return;
}
__attribute__((noinline)) void fn_0042fa92(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 0042fa92 MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x42fa92u; recomp_jump(c, 0x42fa99u); return;
}
__attribute__((noinline)) void fn_0042fa99(X86 *RECOMP_CTX c) {
    {   /* 0042fa99 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fa9a CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42faa0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fa9au; recomp_jump(c, 0x42faa0u); return;
}
__attribute__((noinline)) void fn_0042faa0(X86 *RECOMP_CTX c) {
    {   /* 0042faa0 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42faa2u; recomp_jump(c, 0x42faaau); return; }  /* 0042faa2 JE 0x42faaa */
    c->eip = 0x42faa2u; recomp_jump(c, 0x42faa4u); return;
}
__attribute__((noinline)) void fn_0042faa4(X86 *RECOMP_CTX c) {
    {   /* 0042faa4 CMP dword ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    if (c->eflags_zf) { c->eip = 0x42faa8u; recomp_jump(c, 0x42fa3du); return; }  /* 0042faa8 JE 0x42fa3d */
    c->eip = 0x42faa8u; recomp_jump(c, 0x42faaau); return;
}
__attribute__((noinline)) void fn_0042faaa(X86 *RECOMP_CTX c) {
    {   /* 0042faaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x42faaau; recomp_jump(c, 0x42faabu); return;
}
__attribute__((noinline)) void fn_0042faab(X86 *RECOMP_CTX c) {
    {   /* 0042faab POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042faac POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042faad POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0042faae RET 0x10 */
}
__attribute__((noinline)) void fn_0042fac0(X86 *RECOMP_CTX c) {
    {   /* 0042fac0 SUB ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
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
    {   /* 0042fac3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fac4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fac5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0042fac6 MOV EDI,dword ptr [ESP + 0x28] */
    {   /* 0042faca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042facb MOV ESI,ECX */
    c->r[3] = rd32((c->r[6] + 0x80u));  /* 0042facd MOV EBX,dword ptr [ESI + 0x80] */
    {   /* 0042fad3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fad5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0042fad6 LEA ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0042fada MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 0042fae2 CALL 0x70a730 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fae7u);
        recomp_call(c, 0x70a730u);
    }
    c->eip = 0x42fae2u; recomp_jump(c, 0x42fae7u); return;
}
__attribute__((noinline)) void fn_0042fae7(X86 *RECOMP_CTX c) {
    {   /* 0042fae7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fae8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042faea PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0042faeb LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0042faef CALL 0x70a730 */
        c->r[4] -= 4; wr32(c->r[4], 0x42faf4u);
        recomp_call(c, 0x70a730u);
    }
    c->eip = 0x42faefu; recomp_jump(c, 0x42faf4u); return;
}
__attribute__((noinline)) void fn_0042faf4(X86 *RECOMP_CTX c) {
    {   /* 0042faf4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042faf5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042faf6 CALL 0x42bf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fafbu);
        recomp_call(c, 0x42bf70u);
    }
    c->eip = 0x42faf6u; recomp_jump(c, 0x42fafbu); return;
}
__attribute__((noinline)) void fn_0042fafb(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0042fafb MOV EDI,EAX */
    {   /* 0042fafd ADD ESP,0x10 */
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
    {   /* 0042fb00 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42fb02u; recomp_jump(c, 0x42fb0du); return; }  /* 0042fb02 JNE 0x42fb0d */
    c->eip = 0x42fb02u; recomp_jump(c, 0x42fb04u); return;
}
__attribute__((noinline)) void fn_0042fb04(X86 *RECOMP_CTX c) {
    {   /* 0042fb04 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042fb05 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042fb06 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042fb07 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0042fb0a RET 0xc */
}
__attribute__((noinline)) void fn_0042fb0d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0042fb0d MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0042fb11 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0042fb15 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0042fb16 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0042fb1a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fb1b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fb1c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042fb1d MOV ECX,ESI */
    {   /* 0042fb1f CALL 0x42fa10 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fb24u);
        recomp_call(c, 0x42fa10u);
    }
    c->eip = 0x42fb1fu; recomp_jump(c, 0x42fb24u); return;
}
__attribute__((noinline)) void fn_0042fb24(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0042fb24 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0042fb28 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fb2au; recomp_jump(c, 0x42fb34u); return; }  /* 0042fb2a JE 0x42fb34 */
    c->eip = 0x42fb2au; recomp_jump(c, 0x42fb2cu); return;
}
__attribute__((noinline)) void fn_0042fb2c(X86 *RECOMP_CTX c) {
    {   /* 0042fb2c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042fb2d MOV ECX,ESI */
    {   /* 0042fb2f CALL 0x42f8a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fb34u);
        recomp_call(c, 0x42f8a0u);
    }
    c->eip = 0x42fb2fu; recomp_jump(c, 0x42fb34u); return;
}
__attribute__((noinline)) void fn_0042fb34(X86 *RECOMP_CTX c) {
    {   /* 0042fb34 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042fb35 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0042fb36 MOV EAX,EBX */
    {   /* 0042fb38 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042fb39 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0042fb3c RET 0xc */
}
__attribute__((noinline)) void fn_0042fb40(X86 *RECOMP_CTX c) {
    {   /* 0042fb40 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fb42 PUSH 0x975cf8 */
        uint32_t v_ = 0x975cf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0042fb47 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0042fb4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0042fb4e MOV dword ptr FS:[0x0],ESP */
    {   /* 0042fb55 SUB ESP,0x10 */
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
    {   /* 0042fb58 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0042fb59 MOV EBP,ECX */
    c->r[0] = rd32((c->r[5] + 0xa0u));  /* 0042fb5b MOV EAX,dword ptr [EBP + 0xa0] */
    {   /* 0042fb61 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0042fb63 MOV dword ptr [ESP + 0x8],0x0 */
    if (c->eflags_zf) { c->eip = 0x42fb6bu; recomp_jump(c, 0x42fd71u); return; }  /* 0042fb6b JE 0x42fd71 */
    c->eip = 0x42fb6bu; recomp_jump(c, 0x42fb71u); return;
}
__attribute__((noinline)) void fn_0042fb71(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x98u));  /* 0042fb71 MOV ECX,dword ptr [EBP + 0x98] */
    {   /* 0042fb77 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0042fb79 MOV dword ptr [ESP + 0xc],ECX */
    if (c->eflags_zf) { c->eip = 0x42fb7du; recomp_jump(c, 0x42fd71u); return; }  /* 0042fb7d JE 0x42fd71 */
    c->eip = 0x42fb7du; recomp_jump(c, 0x42fb83u); return;
}
__attribute__((noinline)) void fn_0042fb83(X86 *RECOMP_CTX c) {
    {   /* 0042fb83 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fb84 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fb85 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x42fb86u; recomp_jump(c, 0x42fb90u); return;  /* 0042fb86 JMP 0x42fb90 */
}
__attribute__((noinline)) void fn_0042fb88(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0042fb88 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[4] = c->r[4];  /* 0042fb8c LEA ESP,dword ptr [ESP] */
    c->eip = 0x42fb8cu; recomp_jump(c, 0x42fb90u); return;
}
__attribute__((noinline)) void fn_0042fb90(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x30u));  /* 0042fb90 MOV EBX,dword ptr [ESP + 0x30] */
    c->r[0] = rd32((c->r[3] + 0x114u));  /* 0042fb94 MOV EAX,dword ptr [EBX + 0x114] */
    {   /* 0042fb9a CMP EAX,0x5 */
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
    if (c->eflags_zf) { c->eip = 0x42fb9du; recomp_jump(c, 0x42fd6eu); return; }  /* 0042fb9d JE 0x42fd6e */
    c->eip = 0x42fb9du; recomp_jump(c, 0x42fba3u); return;
}
__attribute__((noinline)) void fn_0042fba3(X86 *RECOMP_CTX c) {
    {   /* 0042fba3 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x42fba6u; recomp_jump(c, 0x42fbb2u); return; }  /* 0042fba6 JNE 0x42fbb2 */
    c->eip = 0x42fba6u; recomp_jump(c, 0x42fba8u); return;
}
__attribute__((noinline)) void fn_0042fba8(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x114u), (uint32_t)(0x7u));  /* 0042fba8 MOV dword ptr [EBX + 0x114],0x7 */
    c->eip = 0x42fba8u; recomp_jump(c, 0x42fbb2u); return;
}
__attribute__((noinline)) void fn_0042fbb2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x8u));  /* 0042fbb2 MOV EDI,dword ptr [ECX + 0x8] */
    {   /* 0042fbb5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fbb7u; recomp_jump(c, 0x42fc0eu); return; }  /* 0042fbb7 JE 0x42fc0e */
    c->eip = 0x42fbb7u; recomp_jump(c, 0x42fbb9u); return;
}
__attribute__((noinline)) void fn_0042fbb9(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0x100u);  /* 0042fbb9 LEA ESI,dword ptr [EBP + 0x100] */
    {   /* 0042fbbf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fbc0 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42fbc6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fbc0u; recomp_jump(c, 0x42fbc6u); return;
}
__attribute__((noinline)) void fn_0042fbc6(X86 *RECOMP_CTX c) {
    {   /* 0042fbc6 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fbccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fbc6u; recomp_jump(c, 0x42fbccu); return;
}
__attribute__((noinline)) void fn_0042fbcc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042fbcc MOV dword ptr [ESI + 0x78],EAX */
    {   /* 0042fbcf INC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    c->r[0] = (c->r[4] + 0x14u);  /* 0042fbd2 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0042fbd6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fbd7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xa4u);  /* 0042fbd8 LEA ECX,dword ptr [EBP + 0xa4] */
    {   /* 0042fbde CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fbe3u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x42fbdeu; recomp_jump(c, 0x42fbe3u); return;
}
__attribute__((noinline)) void fn_0042fbe3(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 0042fbe3 MOV byte ptr [ESP + 0x13],AL */
    {   /* 0042fbe7 DEC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42fbeau; recomp_jump(c, 0x42fbf3u); return; }  /* 0042fbea JNE 0x42fbf3 */
    c->eip = 0x42fbeau; recomp_jump(c, 0x42fbecu); return;
}
__attribute__((noinline)) void fn_0042fbec(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 0042fbec MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x42fbecu; recomp_jump(c, 0x42fbf3u); return;
}
__attribute__((noinline)) void fn_0042fbf3(X86 *RECOMP_CTX c) {
    {   /* 0042fbf3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fbf4 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fbfau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fbf4u; recomp_jump(c, 0x42fbfau); return;
}
__attribute__((noinline)) void fn_0042fbfa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0042fbfa MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0042fbfe TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fc00u; recomp_jump(c, 0x42fc0eu); return; }  /* 0042fc00 JE 0x42fc0e */
    c->eip = 0x42fc00u; recomp_jump(c, 0x42fc02u); return;
}
__attribute__((noinline)) void fn_0042fc02(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0042fc02 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0042fc06 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42fc08u; recomp_jump(c, 0x42fd62u); return; }  /* 0042fc08 JNE 0x42fd62 */
    c->eip = 0x42fc08u; recomp_jump(c, 0x42fc0eu); return;
}
__attribute__((noinline)) void fn_0042fc0e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x120u));  /* 0042fc0e MOV ESI,dword ptr [EBX + 0x120] */
    {   /* 0042fc14 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fc16u; recomp_jump(c, 0x42fc38u); return; }  /* 0042fc16 JE 0x42fc38 */
    c->eip = 0x42fc16u; recomp_jump(c, 0x42fc18u); return;
}
__attribute__((noinline)) void fn_0042fc18(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x12cu));  /* 0042fc18 MOV EAX,dword ptr [EBX + 0x12c] */
    c->r[1] = rd32((c->r[3] + 0x128u));  /* 0042fc1e MOV ECX,dword ptr [EBX + 0x128] */
    c->r[2] = rd32((c->r[5] + 0x80u));  /* 0042fc24 MOV EDX,dword ptr [EBP + 0x80] */
    {   /* 0042fc2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc2b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0042fc2c LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0042fc30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc31 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc32 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc33 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x42fc35u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fc33u; recomp_jump(c, 0x42fc35u); return;
}
__attribute__((noinline)) void fn_0042fc35(X86 *RECOMP_CTX c) {
    {   /* 0042fc35 ADD ESP,0x14 */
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
    c->eip = 0x42fc35u; recomp_jump(c, 0x42fc38u); return;
}
__attribute__((noinline)) void fn_0042fc38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x80u));  /* 0042fc38 MOV EAX,dword ptr [EBP + 0x80] */
    {   /* 0042fc3e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc40 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc43 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc44 CALL 0x42dde0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fc49u);
        recomp_call(c, 0x42dde0u);
    }
    c->eip = 0x42fc44u; recomp_jump(c, 0x42fc49u); return;
}
__attribute__((noinline)) void fn_0042fc49(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x40u));  /* 0042fc49 MOV ESI,dword ptr [ESP + 0x40] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x130u))) & 0xffu);  /* 0042fc4d MOV CL,byte ptr [ESI + 0x130] */
    {   /* 0042fc53 ADD ESP,0x10 */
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
    {   /* 0042fc56 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0042fc58 MOV dword ptr [ESP + 0x14],EAX */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0042fc5c MOV BL,0x1 */
    if (c->eflags_zf) { c->eip = 0x42fc5eu; recomp_jump(c, 0x42fcd1u); return; }  /* 0042fc5e JE 0x42fcd1 */
    c->eip = 0x42fc5eu; recomp_jump(c, 0x42fc60u); return;
}
__attribute__((noinline)) void fn_0042fc60(X86 *RECOMP_CTX c) {
    {   /* 0042fc60 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fc62u; recomp_jump(c, 0x42fceau); return; }  /* 0042fc62 JE 0x42fcea */
    c->eip = 0x42fc62u; recomp_jump(c, 0x42fc68u); return;
}
__attribute__((noinline)) void fn_0042fc68(X86 *RECOMP_CTX c) {
    {   /* 0042fc68 CMP dword ptr [EBP + 0x80],0x1 */
        uint32_t ad_ = (c->r[5] + 0x80u);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42fc6fu; recomp_jump(c, 0x42fcd1u); return; }  /* 0042fc6f JNE 0x42fcd1 */
    c->eip = 0x42fc6fu; recomp_jump(c, 0x42fc71u); return;
}
__attribute__((noinline)) void fn_0042fc71(X86 *RECOMP_CTX c) {
    {   /* 0042fc71 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc73 PUSH 0xacf768 */
        uint32_t v_ = 0xacf768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc78 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc79 CALL 0x6f3830 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fc7eu);
        recomp_call(c, 0x6f3830u);
    }
    c->eip = 0x42fc79u; recomp_jump(c, 0x42fc7eu); return;
}
__attribute__((noinline)) void fn_0042fc7e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0042fc7e MOV ESI,EAX */
    {   /* 0042fc80 ADD ESP,0xc */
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
    {   /* 0042fc83 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0042fc85 MOV dword ptr [ESP + 0x1c],ESI */
    if (c->eflags_zf) { c->eip = 0x42fc89u; recomp_jump(c, 0x42fc95u); return; }  /* 0042fc89 JE 0x42fc95 */
    c->eip = 0x42fc89u; recomp_jump(c, 0x42fc8bu); return;
}
__attribute__((noinline)) void fn_0042fc8b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0042fc8b LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0042fc8e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fc8f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fc95u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fc8fu; recomp_jump(c, 0x42fc95u); return;
}
__attribute__((noinline)) void fn_0042fc95(X86 *RECOMP_CTX c) {
    {   /* 0042fc95 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0042fc96 MOV ECX,EBP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0042fc98 MOV dword ptr [ESP + 0x2c],0x0 */
    {   /* 0042fca0 CALL 0x42f8a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fca5u);
        recomp_call(c, 0x42f8a0u);
    }
    c->eip = 0x42fca0u; recomp_jump(c, 0x42fca5u); return;
}
__attribute__((noinline)) void fn_0042fca5(X86 *RECOMP_CTX c) {
    {   /* 0042fca5 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042fca7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0042fca9 MOV dword ptr [ESP + 0x28],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x42fcb1u; recomp_jump(c, 0x42fcc9u); return; }  /* 0042fcb1 JE 0x42fcc9 */
    c->eip = 0x42fcb1u; recomp_jump(c, 0x42fcb3u); return;
}
__attribute__((noinline)) void fn_0042fcb3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0042fcb3 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0042fcb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fcb7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42fcbdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fcb7u; recomp_jump(c, 0x42fcbdu); return;
}
__attribute__((noinline)) void fn_0042fcbd(X86 *RECOMP_CTX c) {
    {   /* 0042fcbd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42fcbfu; recomp_jump(c, 0x42fcc9u); return; }  /* 0042fcbf JNE 0x42fcc9 */
    c->eip = 0x42fcbfu; recomp_jump(c, 0x42fcc1u); return;
}
__attribute__((noinline)) void fn_0042fcc1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0042fcc1 MOV EDX,dword ptr [ESI] */
    {   /* 0042fcc3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042fcc5 MOV ECX,ESI */
    {   /* 0042fcc7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x42fcc9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fcc7u; recomp_jump(c, 0x42fcc9u); return;
}
__attribute__((noinline)) void fn_0042fcc9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0042fcc9 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[6] = rd32((c->r[4] + 0x30u));  /* 0042fccd MOV ESI,dword ptr [ESP + 0x30] */
    c->eip = 0x42fccdu; recomp_jump(c, 0x42fcd1u); return;
}
__attribute__((noinline)) void fn_0042fcd1(X86 *RECOMP_CTX c) {
    {   /* 0042fcd1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fcd3u; recomp_jump(c, 0x42fceau); return; }  /* 0042fcd3 JE 0x42fcea */
    c->eip = 0x42fcd3u; recomp_jump(c, 0x42fcd5u); return;
}
__attribute__((noinline)) void fn_0042fcd5(X86 *RECOMP_CTX c) {
    {   /* 0042fcd5 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fcd7u; recomp_jump(c, 0x42fce2u); return; }  /* 0042fcd7 JE 0x42fce2 */
    c->eip = 0x42fcd7u; recomp_jump(c, 0x42fcd9u); return;
}
__attribute__((noinline)) void fn_0042fcd9(X86 *RECOMP_CTX c) {
    {   /* 0042fcd9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fcda PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0042fcdb MOV ECX,EBP */
    {   /* 0042fcdd CALL 0x42f840 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fce2u);
        recomp_call(c, 0x42f840u);
    }
    c->eip = 0x42fcddu; recomp_jump(c, 0x42fce2u); return;
}
__attribute__((noinline)) void fn_0042fce2(X86 *RECOMP_CTX c) {
    {   /* 0042fce2 INC dword ptr [ESI + 0x12c] */
        uint32_t ad_ = (c->r[6] + 0x12cu);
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
    c->eip = 0x42fce8u; recomp_jump(c, 0x42fd2eu); return;  /* 0042fce8 JMP 0x42fd2e */
}
__attribute__((noinline)) void fn_0042fcea(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0x100u);  /* 0042fcea LEA ESI,dword ptr [EBP + 0x100] */
    {   /* 0042fcf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fcf1 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42fcf7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fcf1u; recomp_jump(c, 0x42fcf7u); return;
}
__attribute__((noinline)) void fn_0042fcf7(X86 *RECOMP_CTX c) {
    {   /* 0042fcf7 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fcfdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fcf7u; recomp_jump(c, 0x42fcfdu); return;
}
__attribute__((noinline)) void fn_0042fcfd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 0042fcfd MOV ECX,dword ptr [ESI + 0x7c] */
    {   /* 0042fd00 INC ECX */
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
    {   /* 0042fd01 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042fd03 MOV dword ptr [ESI + 0x78],EAX */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[1]));  /* 0042fd06 MOV dword ptr [ESI + 0x7c],ECX */
    if (c->eflags_zf) { c->eip = 0x42fd09u; recomp_jump(c, 0x42fd17u); return; }  /* 0042fd09 JE 0x42fd17 */
    c->eip = 0x42fd09u; recomp_jump(c, 0x42fd0bu); return;
}
__attribute__((noinline)) void fn_0042fd0b(X86 *RECOMP_CTX c) {
    {   /* 0042fd0b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xa4u);  /* 0042fd0c LEA ECX,dword ptr [EBP + 0xa4] */
    {   /* 0042fd12 CALL 0x6e2f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fd17u);
        recomp_call(c, 0x6e2f60u);
    }
    c->eip = 0x42fd12u; recomp_jump(c, 0x42fd17u); return;
}
__attribute__((noinline)) void fn_0042fd17(X86 *RECOMP_CTX c) {
    {   /* 0042fd17 DEC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42fd1au; recomp_jump(c, 0x42fd23u); return; }  /* 0042fd1a JNE 0x42fd23 */
    c->eip = 0x42fd1au; recomp_jump(c, 0x42fd1cu); return;
}
__attribute__((noinline)) void fn_0042fd1c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 0042fd1c MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x42fd1cu; recomp_jump(c, 0x42fd23u); return;
}
__attribute__((noinline)) void fn_0042fd23(X86 *RECOMP_CTX c) {
    {   /* 0042fd23 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fd24 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fd2au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fd24u; recomp_jump(c, 0x42fd2au); return;
}
__attribute__((noinline)) void fn_0042fd2a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x30u));  /* 0042fd2a MOV ESI,dword ptr [ESP + 0x30] */
    c->eip = 0x42fd2au; recomp_jump(c, 0x42fd2eu); return;
}
__attribute__((noinline)) void fn_0042fd2e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x124u));  /* 0042fd2e MOV EAX,dword ptr [ESI + 0x124] */
    {   /* 0042fd34 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fd36u; recomp_jump(c, 0x42fd58u); return; }  /* 0042fd36 JE 0x42fd58 */
    c->eip = 0x42fd36u; recomp_jump(c, 0x42fd38u); return;
}
__attribute__((noinline)) void fn_0042fd38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x12cu));  /* 0042fd38 MOV ECX,dword ptr [ESI + 0x12c] */
    c->r[2] = rd32((c->r[6] + 0x128u));  /* 0042fd3e MOV EDX,dword ptr [ESI + 0x128] */
    {   /* 0042fd44 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fd45 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x80u));  /* 0042fd46 MOV EDX,dword ptr [EBP + 0x80] */
    c->r[1] = (c->r[4] + 0x1cu);  /* 0042fd4c LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0042fd50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fd51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fd52 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fd53 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x42fd55u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fd53u; recomp_jump(c, 0x42fd55u); return;
}
__attribute__((noinline)) void fn_0042fd55(X86 *RECOMP_CTX c) {
    {   /* 0042fd55 ADD ESP,0x14 */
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
    c->eip = 0x42fd55u; recomp_jump(c, 0x42fd58u); return;
}
__attribute__((noinline)) void fn_0042fd58(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0042fd58 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32(c->r[0]);  /* 0042fd5c MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0042fd5e MOV dword ptr [ESP + 0x18],ECX */
    c->eip = 0x42fd5eu; recomp_jump(c, 0x42fd62u); return;
}
__attribute__((noinline)) void fn_0042fd62(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0042fd62 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0042fd66 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42fd68u; recomp_jump(c, 0x42fb88u); return; }  /* 0042fd68 JNE 0x42fb88 */
    c->eip = 0x42fd68u; recomp_jump(c, 0x42fd6eu); return;
}
__attribute__((noinline)) void fn_0042fd6e(X86 *RECOMP_CTX c) {
    {   /* 0042fd6e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042fd6f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042fd70 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x42fd70u; recomp_jump(c, 0x42fd71u); return;
}
__attribute__((noinline)) void fn_0042fd71(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0042fd71 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0042fd75 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042fd76 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042fd7d ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042fd80 RET 0x4 */
}
__attribute__((noinline)) void fn_0042fd90(X86 *RECOMP_CTX c) {
    {   /* 0042fd90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fd91 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fd92 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042fd93 MOV ESI,ECX */
    {   /* 0042fd95 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x200u);  /* 0042fd96 LEA EBP,dword ptr [ESI + 0x200] */
    {   /* 0042fd9c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fd9d CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42fda3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fd9du; recomp_jump(c, 0x42fda3u); return;
}
__attribute__((noinline)) void fn_0042fda3(X86 *RECOMP_CTX c) {
    {   /* 0042fda3 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fda9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fda3u; recomp_jump(c, 0x42fda9u); return;
}
__attribute__((noinline)) void fn_0042fda9(X86 *RECOMP_CTX c) {
    {   /* 0042fda9 INC dword ptr [EBP + 0x7c] */
        uint32_t ad_ = (c->r[5] + 0x7cu);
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
    wr32((c->r[5] + 0x78u), (uint32_t)(c->r[0]));  /* 0042fdac MOV dword ptr [EBP + 0x78],EAX */
    c->r[1] = rd32((c->r[6] + 0x104u));  /* 0042fdaf MOV ECX,dword ptr [ESI + 0x104] */
    c->r[7] = (c->r[6] + 0x100u);  /* 0042fdb5 LEA EDI,dword ptr [ESI + 0x100] */
    {   /* 0042fdbb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042fdbd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42fdbfu; recomp_jump(c, 0x42fdd3u); return; }  /* 0042fdbf JBE 0x42fdd3 */
    c->eip = 0x42fdbfu; recomp_jump(c, 0x42fdc1u); return;
}
__attribute__((noinline)) void fn_0042fdc1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0042fdc1 MOV ESI,dword ptr [EDI + 0x8] */
    c->r[2] = c->r[6];  /* 0042fdc4 MOV EDX,ESI */
    c->eip = 0x42fdc4u; recomp_jump(c, 0x42fdc6u); return;
}
__attribute__((noinline)) void fn_0042fdc6(X86 *RECOMP_CTX c) {
    {   /* 0042fdc6 CMP dword ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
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
    if (!c->eflags_zf) { c->eip = 0x42fdc9u; recomp_jump(c, 0x42fdedu); return; }  /* 0042fdc9 JNE 0x42fded */
    c->eip = 0x42fdc9u; recomp_jump(c, 0x42fdcbu); return;
}
__attribute__((noinline)) void fn_0042fdcb(X86 *RECOMP_CTX c) {
    {   /* 0042fdcb INC EAX */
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
    {   /* 0042fdcc ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 0042fdcf CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x42fdd1u; recomp_jump(c, 0x42fdc6u); return; }  /* 0042fdd1 JB 0x42fdc6 */
    c->eip = 0x42fdd1u; recomp_jump(c, 0x42fdd3u); return;
}
__attribute__((noinline)) void fn_0042fdd3(X86 *RECOMP_CTX c) {
    {   /* 0042fdd3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42fdd3u; recomp_jump(c, 0x42fdd5u); return;
}
__attribute__((noinline)) void fn_0042fdd5(X86 *RECOMP_CTX c) {
    {   /* 0042fdd5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0042fdd7 MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x42fdd9u; recomp_jump(c, 0x42fe30u); return; }  /* 0042fdd9 JE 0x42fe30 */
    c->eip = 0x42fdd9u; recomp_jump(c, 0x42fddbu); return;
}
__attribute__((noinline)) void fn_0042fddb(X86 *RECOMP_CTX c) {
    c->eip = 0x42fddbu; recomp_jump(c, 0x42fde0u); return;  /* 0042fddb JMP 0x42fde0 */
}
__attribute__((noinline)) void fn_0042fde0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0042fde0 MOV EAX,dword ptr [ESI] */
    {   /* 0042fde2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[6] + 0x8u));  /* 0042fde4 MOV EBX,dword ptr [ESI + 0x8] */
    if (c->eflags_zf) { c->eip = 0x42fde7u; recomp_jump(c, 0x42fdf2u); return; }  /* 0042fde7 JE 0x42fdf2 */
    c->eip = 0x42fde7u; recomp_jump(c, 0x42fde9u); return;
}
__attribute__((noinline)) void fn_0042fde9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0042fde9 MOV ESI,EAX */
    c->eip = 0x42fdebu; recomp_jump(c, 0x42fe20u); return;  /* 0042fdeb JMP 0x42fe20 */
}
__attribute__((noinline)) void fn_0042fded(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 0042fded MOV EAX,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x42fdf0u; recomp_jump(c, 0x42fdd5u); return;  /* 0042fdf0 JMP 0x42fdd5 */
}
__attribute__((noinline)) void fn_0042fdf2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0042fdf2 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[7]);  /* 0042fdf5 MOV EAX,dword ptr [EDI] */
    {   /* 0042fdf7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0042fdf8 MOV ECX,EDI */
    {   /* 0042fdfa CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x42fdfdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fdfau; recomp_jump(c, 0x42fdfdu); return;
}
__attribute__((noinline)) void fn_0042fdfd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0042fdfd MOV EDX,dword ptr [EDI + 0x4] */
    {   /* 0042fe00 INC EAX */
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
    {   /* 0042fe01 CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x42fe03u; recomp_jump(c, 0x42fe1eu); return; }  /* 0042fe03 JAE 0x42fe1e */
    c->eip = 0x42fe03u; recomp_jump(c, 0x42fe05u); return;
}
__attribute__((noinline)) void fn_0042fe05(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0042fe05 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[1] = (c->r[1] + c->r[0] * 4u);  /* 0042fe08 LEA ECX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x42fe0bu; recomp_jump(c, 0x42fe10u); return;  /* 0042fe0b JMP 0x42fe10 */
}
__attribute__((noinline)) void fn_0042fe10(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 0042fe10 MOV ESI,dword ptr [ECX] */
    {   /* 0042fe12 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42fe14u; recomp_jump(c, 0x42fe20u); return; }  /* 0042fe14 JNE 0x42fe20 */
    c->eip = 0x42fe14u; recomp_jump(c, 0x42fe16u); return;
}
__attribute__((noinline)) void fn_0042fe16(X86 *RECOMP_CTX c) {
    {   /* 0042fe16 INC EAX */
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
    {   /* 0042fe17 ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    {   /* 0042fe1a CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x42fe1cu; recomp_jump(c, 0x42fe10u); return; }  /* 0042fe1c JB 0x42fe10 */
    c->eip = 0x42fe1cu; recomp_jump(c, 0x42fe1eu); return;
}
__attribute__((noinline)) void fn_0042fe1e(X86 *RECOMP_CTX c) {
    {   /* 0042fe1e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42fe1eu; recomp_jump(c, 0x42fe20u); return;
}
__attribute__((noinline)) void fn_0042fe20(X86 *RECOMP_CTX c) {
    {   /* 0042fe20 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42fe22u; recomp_jump(c, 0x42fe2cu); return; }  /* 0042fe22 JE 0x42fe2c */
    c->eip = 0x42fe22u; recomp_jump(c, 0x42fe24u); return;
}
__attribute__((noinline)) void fn_0042fe24(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0042fe24 MOV EDX,dword ptr [EBX] */
    {   /* 0042fe26 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0042fe28 MOV ECX,EBX */
    {   /* 0042fe2a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x42fe2cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fe2au; recomp_jump(c, 0x42fe2cu); return;
}
__attribute__((noinline)) void fn_0042fe2c(X86 *RECOMP_CTX c) {
    {   /* 0042fe2c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42fe2eu; recomp_jump(c, 0x42fde0u); return; }  /* 0042fe2e JNE 0x42fde0 */
    c->eip = 0x42fe2eu; recomp_jump(c, 0x42fe30u); return;
}
__attribute__((noinline)) void fn_0042fe30(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0042fe30 MOV ECX,EDI */
    {   /* 0042fe32 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42fe37u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x42fe32u; recomp_jump(c, 0x42fe37u); return;
}
__attribute__((noinline)) void fn_0042fe37(X86 *RECOMP_CTX c) {
    {   /* 0042fe37 DEC dword ptr [EBP + 0x7c] */
        uint32_t ad_ = (c->r[5] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42fe3au; recomp_jump(c, 0x42fe43u); return; }  /* 0042fe3a JNE 0x42fe43 */
    c->eip = 0x42fe3au; recomp_jump(c, 0x42fe3cu); return;
}
__attribute__((noinline)) void fn_0042fe3c(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x78u), (uint32_t)(0x0u));  /* 0042fe3c MOV dword ptr [EBP + 0x78],0x0 */
    c->eip = 0x42fe3cu; recomp_jump(c, 0x42fe43u); return;
}
__attribute__((noinline)) void fn_0042fe43(X86 *RECOMP_CTX c) {
    {   /* 0042fe43 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fe44 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fe4au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fe44u; recomp_jump(c, 0x42fe4au); return;
}
__attribute__((noinline)) void fn_0042fe4a(X86 *RECOMP_CTX c) {
    {   /* 0042fe4a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042fe4b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042fe4c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042fe4d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042fe4e RET */
}
__attribute__((noinline)) void fn_0042fe50(X86 *RECOMP_CTX c) {
    {   /* 0042fe50 SUB ESP,0x8 */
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
    {   /* 0042fe53 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fe54 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fe55 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042fe56 MOV ESI,ECX */
    {   /* 0042fe58 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x180u);  /* 0042fe59 LEA EBP,dword ptr [ESI + 0x180] */
    {   /* 0042fe5f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x17u), (uint8_t)(0x1u));  /* 0042fe60 MOV byte ptr [ESP + 0x17],0x1 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 0042fe65 MOV dword ptr [ESP + 0x18],EBP */
    {   /* 0042fe69 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42fe6fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fe69u; recomp_jump(c, 0x42fe6fu); return;
}
__attribute__((noinline)) void fn_0042fe6f(X86 *RECOMP_CTX c) {
    {   /* 0042fe6f CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fe75u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fe6fu; recomp_jump(c, 0x42fe75u); return;
}
__attribute__((noinline)) void fn_0042fe75(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x7cu));  /* 0042fe75 MOV EDI,dword ptr [EBP + 0x7c] */
    {   /* 0042fe78 INC EDI */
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
    wr32((c->r[5] + 0x78u), (uint32_t)(c->r[0]));  /* 0042fe79 MOV dword ptr [EBP + 0x78],EAX */
    c->r[3] = (c->r[6] + 0x100u);  /* 0042fe7c LEA EBX,dword ptr [ESI + 0x100] */
    wr32((c->r[5] + 0x7cu), (uint32_t)(c->r[7]));  /* 0042fe82 MOV dword ptr [EBP + 0x7c],EDI */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0042fe85 MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 0042fe88 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042fe8a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x42fe8cu; recomp_jump(c, 0x42fea0u); return; }  /* 0042fe8c JBE 0x42fea0 */
    c->eip = 0x42fe8cu; recomp_jump(c, 0x42fe8eu); return;
}
__attribute__((noinline)) void fn_0042fe8e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x8u));  /* 0042fe8e MOV ESI,dword ptr [EBX + 0x8] */
    c->r[2] = c->r[6];  /* 0042fe91 MOV EDX,ESI */
    c->eip = 0x42fe91u; recomp_jump(c, 0x42fe93u); return;
}
__attribute__((noinline)) void fn_0042fe93(X86 *RECOMP_CTX c) {
    {   /* 0042fe93 CMP dword ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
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
    if (!c->eflags_zf) { c->eip = 0x42fe96u; recomp_jump(c, 0x42febdu); return; }  /* 0042fe96 JNE 0x42febd */
    c->eip = 0x42fe96u; recomp_jump(c, 0x42fe98u); return;
}
__attribute__((noinline)) void fn_0042fe98(X86 *RECOMP_CTX c) {
    {   /* 0042fe98 INC EAX */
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
    {   /* 0042fe99 ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 0042fe9c CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x42fe9eu; recomp_jump(c, 0x42fe93u); return; }  /* 0042fe9e JB 0x42fe93 */
    c->eip = 0x42fe9eu; recomp_jump(c, 0x42fea0u); return;
}
__attribute__((noinline)) void fn_0042fea0(X86 *RECOMP_CTX c) {
    {   /* 0042fea0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42fea0u; recomp_jump(c, 0x42fea2u); return;
}
__attribute__((noinline)) void fn_0042fea2(X86 *RECOMP_CTX c) {
    {   /* 0042fea2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0042fea4 MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x42fea6u; recomp_jump(c, 0x42ff40u); return; }  /* 0042fea6 JE 0x42ff40 */
    c->eip = 0x42fea6u; recomp_jump(c, 0x42feacu); return;
}
__attribute__((noinline)) void fn_0042feac(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0042feac LEA ESP,dword ptr [ESP] */
    c->eip = 0x42feacu; recomp_jump(c, 0x42feb0u); return;
}
__attribute__((noinline)) void fn_0042feb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0042feb0 MOV EAX,dword ptr [EDI] */
    {   /* 0042feb2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[7] + 0x8u));  /* 0042feb4 MOV EBP,dword ptr [EDI + 0x8] */
    if (c->eflags_zf) { c->eip = 0x42feb7u; recomp_jump(c, 0x42fec2u); return; }  /* 0042feb7 JE 0x42fec2 */
    c->eip = 0x42feb7u; recomp_jump(c, 0x42feb9u); return;
}
__attribute__((noinline)) void fn_0042feb9(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0042feb9 MOV EDI,EAX */
    c->eip = 0x42febbu; recomp_jump(c, 0x42fef0u); return;  /* 0042febb JMP 0x42fef0 */
}
__attribute__((noinline)) void fn_0042febd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 0042febd MOV EAX,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x42fec0u; recomp_jump(c, 0x42fea2u); return;  /* 0042fec0 JMP 0x42fea2 */
}
__attribute__((noinline)) void fn_0042fec2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0042fec2 MOV ECX,dword ptr [EDI + 0x4] */
    c->r[0] = rd32(c->r[3]);  /* 0042fec5 MOV EAX,dword ptr [EBX] */
    {   /* 0042fec7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0042fec8 MOV ECX,EBX */
    {   /* 0042feca CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x42fecdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fecau; recomp_jump(c, 0x42fecdu); return;
}
__attribute__((noinline)) void fn_0042fecd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0042fecd MOV EDX,dword ptr [EBX + 0x4] */
    {   /* 0042fed0 INC EAX */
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
    {   /* 0042fed1 CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x42fed3u; recomp_jump(c, 0x42feeeu); return; }  /* 0042fed3 JAE 0x42feee */
    c->eip = 0x42fed3u; recomp_jump(c, 0x42fed5u); return;
}
__attribute__((noinline)) void fn_0042fed5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0042fed5 MOV ECX,dword ptr [EBX + 0x8] */
    c->r[1] = (c->r[1] + c->r[0] * 4u);  /* 0042fed8 LEA ECX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x42fedbu; recomp_jump(c, 0x42fee0u); return;  /* 0042fedb JMP 0x42fee0 */
}
__attribute__((noinline)) void fn_0042fee0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[1]);  /* 0042fee0 MOV EDI,dword ptr [ECX] */
    {   /* 0042fee2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42fee4u; recomp_jump(c, 0x42fef0u); return; }  /* 0042fee4 JNE 0x42fef0 */
    c->eip = 0x42fee4u; recomp_jump(c, 0x42fee6u); return;
}
__attribute__((noinline)) void fn_0042fee6(X86 *RECOMP_CTX c) {
    {   /* 0042fee6 INC EAX */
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
    {   /* 0042fee7 ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    {   /* 0042feea CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x42feecu; recomp_jump(c, 0x42fee0u); return; }  /* 0042feec JB 0x42fee0 */
    c->eip = 0x42feecu; recomp_jump(c, 0x42feeeu); return;
}
__attribute__((noinline)) void fn_0042feee(X86 *RECOMP_CTX c) {
    {   /* 0042feee XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42feeeu; recomp_jump(c, 0x42fef0u); return;
}
__attribute__((noinline)) void fn_0042fef0(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0x180u);  /* 0042fef0 LEA ESI,dword ptr [EBP + 0x180] */
    {   /* 0042fef6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042fef7 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42fefdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fef7u; recomp_jump(c, 0x42fefdu); return;
}
__attribute__((noinline)) void fn_0042fefd(X86 *RECOMP_CTX c) {
    {   /* 0042fefd CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42ff03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fefdu; recomp_jump(c, 0x42ff03u); return;
}
__attribute__((noinline)) void fn_0042ff03(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 0042ff03 MOV ECX,dword ptr [ESI + 0x7c] */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042ff06 MOV dword ptr [ESI + 0x78],EAX */
    {   /* 0042ff09 INC ECX */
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
    c->r[0] = c->r[1];  /* 0042ff0a MOV EAX,ECX */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[1]));  /* 0042ff0c MOV dword ptr [ESI + 0x7c],ECX */
    c->r[5] = rd32((c->r[5] + 0x90u));  /* 0042ff0f MOV EBP,dword ptr [EBP + 0x90] */
    {   /* 0042ff15 DEC EAX */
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
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[0]));  /* 0042ff16 MOV dword ptr [ESI + 0x7c],EAX */
    if (!c->eflags_zf) { c->eip = 0x42ff19u; recomp_jump(c, 0x42ff22u); return; }  /* 0042ff19 JNE 0x42ff22 */
    c->eip = 0x42ff19u; recomp_jump(c, 0x42ff1bu); return;
}
__attribute__((noinline)) void fn_0042ff1b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 0042ff1b MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x42ff1bu; recomp_jump(c, 0x42ff22u); return;
}
__attribute__((noinline)) void fn_0042ff22(X86 *RECOMP_CTX c) {
    {   /* 0042ff22 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ff23 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42ff29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ff23u; recomp_jump(c, 0x42ff29u); return;
}
__attribute__((noinline)) void fn_0042ff29(X86 *RECOMP_CTX c) {
    {   /* 0042ff29 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x42ff2bu; recomp_jump(c, 0x42ff37u); return; }  /* 0042ff2b JA 0x42ff37 */
    c->eip = 0x42ff2bu; recomp_jump(c, 0x42ff2du); return;
}
__attribute__((noinline)) void fn_0042ff2d(X86 *RECOMP_CTX c) {
    {   /* 0042ff2d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42ff2fu; recomp_jump(c, 0x42feb0u); return; }  /* 0042ff2f JNE 0x42feb0 */
    c->eip = 0x42ff2fu; recomp_jump(c, 0x42ff35u); return;
}
__attribute__((noinline)) void fn_0042ff35(X86 *RECOMP_CTX c) {
    c->eip = 0x42ff35u; recomp_jump(c, 0x42ff3cu); return;  /* 0042ff35 JMP 0x42ff3c */
}
__attribute__((noinline)) void fn_0042ff37(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0042ff37 MOV byte ptr [ESP + 0x13],0x0 */
    c->eip = 0x42ff37u; recomp_jump(c, 0x42ff3cu); return;
}
__attribute__((noinline)) void fn_0042ff3c(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0042ff3c MOV EBP,dword ptr [ESP + 0x14] */
    c->eip = 0x42ff3cu; recomp_jump(c, 0x42ff40u); return;
}
__attribute__((noinline)) void fn_0042ff40(X86 *RECOMP_CTX c) {
    {   /* 0042ff40 DEC dword ptr [EBP + 0x7c] */
        uint32_t ad_ = (c->r[5] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42ff43u; recomp_jump(c, 0x42ff4cu); return; }  /* 0042ff43 JNE 0x42ff4c */
    c->eip = 0x42ff43u; recomp_jump(c, 0x42ff45u); return;
}
__attribute__((noinline)) void fn_0042ff45(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x78u), (uint32_t)(0x0u));  /* 0042ff45 MOV dword ptr [EBP + 0x78],0x0 */
    c->eip = 0x42ff45u; recomp_jump(c, 0x42ff4cu); return;
}
__attribute__((noinline)) void fn_0042ff4c(X86 *RECOMP_CTX c) {
    {   /* 0042ff4c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ff4d CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42ff53u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ff4du; recomp_jump(c, 0x42ff53u); return;
}
__attribute__((noinline)) void fn_0042ff53(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0042ff53 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0042ff57 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042ff58 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042ff59 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042ff5a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042ff5b ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042ff5e RET */
}
__attribute__((noinline)) void fn_0042ff60(X86 *RECOMP_CTX c) {
    {   /* 0042ff60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ff61 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042ff62 MOV EDI,ECX */
    c->r[6] = (c->r[7] + 0x80u);  /* 0042ff64 LEA ESI,dword ptr [EDI + 0x80] */
    {   /* 0042ff6a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ff6b CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42ff71u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ff6bu; recomp_jump(c, 0x42ff71u); return;
}
__attribute__((noinline)) void fn_0042ff71(X86 *RECOMP_CTX c) {
    {   /* 0042ff71 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42ff77u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ff71u; recomp_jump(c, 0x42ff77u); return;
}
__attribute__((noinline)) void fn_0042ff77(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x7cu));  /* 0042ff77 MOV EDX,dword ptr [ESI + 0x7c] */
    {   /* 0042ff7a INC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042ff7b MOV dword ptr [ESI + 0x78],EAX */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[2]));  /* 0042ff7e MOV dword ptr [ESI + 0x7c],EDX */
    c->r[0] = rd32((c->r[7] + 0x114u));  /* 0042ff81 MOV EAX,dword ptr [EDI + 0x114] */
    {   /* 0042ff87 CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x42ff8au; recomp_jump(c, 0x42ff91u); return; }  /* 0042ff8a JE 0x42ff91 */
    c->eip = 0x42ff8au; recomp_jump(c, 0x42ff8cu); return;
}
__attribute__((noinline)) void fn_0042ff8c(X86 *RECOMP_CTX c) {
    {   /* 0042ff8c CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x42ff8fu; recomp_jump(c, 0x42ffc5u); return; }  /* 0042ff8f JNE 0x42ffc5 */
    c->eip = 0x42ff8fu; recomp_jump(c, 0x42ff91u); return;
}
__attribute__((noinline)) void fn_0042ff91(X86 *RECOMP_CTX c) {
    {   /* 0042ff91 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0x9eb0dcu);  /* 0042ff92 MOV EBX,dword ptr [0x9eb0dc] */
    c->eip = 0x42ff98u; recomp_jump(c, 0x42ffa0u); return;  /* 0042ff98 JMP 0x42ffa0 */
}
__attribute__((noinline)) void fn_0042ffa0(X86 *RECOMP_CTX c) {
    {   /* 0042ffa0 CMP dword ptr [EDI + 0x114],0x2 */
        uint32_t ad_ = (c->r[7] + 0x114u);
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
    if (!c->eflags_zf) { c->eip = 0x42ffa7u; recomp_jump(c, 0x42ffb4u); return; }  /* 0042ffa7 JNE 0x42ffb4 */
    c->eip = 0x42ffa7u; recomp_jump(c, 0x42ffa9u); return;
}
__attribute__((noinline)) void fn_0042ffa9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0042ffa9 MOV ECX,EDI */
    {   /* 0042ffab CALL 0x42fe50 */
        c->r[4] -= 4; wr32(c->r[4], 0x42ffb0u);
        recomp_call(c, 0x42fe50u);
    }
    c->eip = 0x42ffabu; recomp_jump(c, 0x42ffb0u); return;
}
__attribute__((noinline)) void fn_0042ffb0(X86 *RECOMP_CTX c) {
    {   /* 0042ffb0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42ffb2u; recomp_jump(c, 0x42ffbau); return; }  /* 0042ffb2 JNE 0x42ffba */
    c->eip = 0x42ffb2u; recomp_jump(c, 0x42ffb4u); return;
}
__attribute__((noinline)) void fn_0042ffb4(X86 *RECOMP_CTX c) {
    {   /* 0042ffb4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ffb6 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x42ffb8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ffb6u; recomp_jump(c, 0x42ffb8u); return;
}
__attribute__((noinline)) void fn_0042ffb8(X86 *RECOMP_CTX c) {
    c->eip = 0x42ffb8u; recomp_jump(c, 0x42ffa0u); return;  /* 0042ffb8 JMP 0x42ffa0 */
}
__attribute__((noinline)) void fn_0042ffba(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x114u), (uint32_t)(0x3u));  /* 0042ffba MOV dword ptr [EDI + 0x114],0x3 */
    {   /* 0042ffc4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x42ffc4u; recomp_jump(c, 0x42ffc5u); return;
}
__attribute__((noinline)) void fn_0042ffc5(X86 *RECOMP_CTX c) {
    {   /* 0042ffc5 DEC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x42ffc8u; recomp_jump(c, 0x42ffd1u); return; }  /* 0042ffc8 JNE 0x42ffd1 */
    c->eip = 0x42ffc8u; recomp_jump(c, 0x42ffcau); return;
}
__attribute__((noinline)) void fn_0042ffca(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 0042ffca MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x42ffcau; recomp_jump(c, 0x42ffd1u); return;
}
__attribute__((noinline)) void fn_0042ffd1(X86 *RECOMP_CTX c) {
    {   /* 0042ffd1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ffd2 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x42ffd8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ffd2u; recomp_jump(c, 0x42ffd8u); return;
}
__attribute__((noinline)) void fn_0042ffd8(X86 *RECOMP_CTX c) {
    {   /* 0042ffd8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042ffd9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0042ffda RET */
}
__attribute__((noinline)) void fn_0042ffe0(X86 *RECOMP_CTX c) {
    {   /* 0042ffe0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ffe1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0042ffe2 MOV EDI,ECX */
    c->r[6] = (c->r[7] + 0x80u);  /* 0042ffe4 LEA ESI,dword ptr [EDI + 0x80] */
    {   /* 0042ffea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042ffeb CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x42fff1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42ffebu; recomp_jump(c, 0x42fff1u); return;
}
__attribute__((noinline)) void fn_0042fff1(X86 *RECOMP_CTX c) {
    {   /* 0042fff1 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x42fff7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42fff1u; recomp_jump(c, 0x42fff7u); return;
}
__attribute__((noinline)) void fn_0042fff7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x7cu));  /* 0042fff7 MOV EDX,dword ptr [ESI + 0x7c] */
    {   /* 0042fffa INC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0042fffb MOV dword ptr [ESI + 0x78],EAX */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[2]));  /* 0042fffe MOV dword ptr [ESI + 0x7c],EDX */
    c->r[0] = rd32((c->r[7] + 0x114u));  /* 00430001 MOV EAX,dword ptr [EDI + 0x114] */
    {   /* 00430007 CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x43000au; recomp_jump(c, 0x430037u); return; }  /* 0043000a JE 0x430037 */
    c->eip = 0x43000au; recomp_jump(c, 0x43000cu); return;
}
bool unit_0042dbab(X86* c, uint32_t va) {
    switch (va) {
    case 0x42dbab: fn_0042dbab(c); return true;
    case 0x42dbba: fn_0042dbba(c); return true;
    case 0x42dbc1: fn_0042dbc1(c); return true;
    case 0x42dbca: fn_0042dbca(c); return true;
    case 0x42dbd4: fn_0042dbd4(c); return true;
    case 0x42dbdb: fn_0042dbdb(c); return true;
    case 0x42dbe2: fn_0042dbe2(c); return true;
    case 0x42dbf1: fn_0042dbf1(c); return true;
    case 0x42dbf3: fn_0042dbf3(c); return true;
    case 0x42dbfb: fn_0042dbfb(c); return true;
    case 0x42dc01: fn_0042dc01(c); return true;
    case 0x42dc0e: fn_0042dc0e(c); return true;
    case 0x42dc15: fn_0042dc15(c); return true;
    case 0x42dc19: fn_0042dc19(c); return true;
    case 0x42dc21: fn_0042dc21(c); return true;
    case 0x42dc23: fn_0042dc23(c); return true;
    case 0x42dc24: fn_0042dc24(c); return true;
    case 0x42dc3e: fn_0042dc3e(c); return true;
    case 0x42dc50: fn_0042dc50(c); return true;
    case 0x42dc6f: fn_0042dc6f(c); return true;
    case 0x42dc70: fn_0042dc70(c); return true;
    case 0x42dc7d: fn_0042dc7d(c); return true;
    case 0x42dc84: fn_0042dc84(c); return true;
    case 0x42dc91: fn_0042dc91(c); return true;
    case 0x42dc98: fn_0042dc98(c); return true;
    case 0x42dc9b: fn_0042dc9b(c); return true;
    case 0x42dca4: fn_0042dca4(c); return true;
    case 0x42dcb0: fn_0042dcb0(c); return true;
    case 0x42dcb7: fn_0042dcb7(c); return true;
    case 0x42dcc3: fn_0042dcc3(c); return true;
    case 0x42dcc9: fn_0042dcc9(c); return true;
    case 0x42dcd9: fn_0042dcd9(c); return true;
    case 0x42dcea: fn_0042dcea(c); return true;
    case 0x42dcfd: fn_0042dcfd(c); return true;
    case 0x42dd0f: fn_0042dd0f(c); return true;
    case 0x42dd13: fn_0042dd13(c); return true;
    case 0x42dd2b: fn_0042dd2b(c); return true;
    case 0x42dd2f: fn_0042dd2f(c); return true;
    case 0x42dd41: fn_0042dd41(c); return true;
    case 0x42dd48: fn_0042dd48(c); return true;
    case 0x42dd52: fn_0042dd52(c); return true;
    case 0x42dd58: fn_0042dd58(c); return true;
    case 0x42dd5e: fn_0042dd5e(c); return true;
    case 0x42dd71: fn_0042dd71(c); return true;
    case 0x42dd83: fn_0042dd83(c); return true;
    case 0x42dd87: fn_0042dd87(c); return true;
    case 0x42dda0: fn_0042dda0(c); return true;
    case 0x42dda4: fn_0042dda4(c); return true;
    case 0x42ddab: fn_0042ddab(c); return true;
    case 0x42ddb4: fn_0042ddb4(c); return true;
    case 0x42ddd0: fn_0042ddd0(c); return true;
    case 0x42dde0: fn_0042dde0(c); return true;
    case 0x42de0d: fn_0042de0d(c); return true;
    case 0x42de1a: fn_0042de1a(c); return true;
    case 0x42de2a: fn_0042de2a(c); return true;
    case 0x42de31: fn_0042de31(c); return true;
    case 0x42de4d: fn_0042de4d(c); return true;
    case 0x42de5a: fn_0042de5a(c); return true;
    case 0x42de6c: fn_0042de6c(c); return true;
    case 0x42de75: fn_0042de75(c); return true;
    case 0x42de7c: fn_0042de7c(c); return true;
    case 0x42de83: fn_0042de83(c); return true;
    case 0x42de90: fn_0042de90(c); return true;
    case 0x42debf: fn_0042debf(c); return true;
    case 0x42dece: fn_0042dece(c); return true;
    case 0x42ded5: fn_0042ded5(c); return true;
    case 0x42dee3: fn_0042dee3(c); return true;
    case 0x42deee: fn_0042deee(c); return true;
    case 0x42def2: fn_0042def2(c); return true;
    case 0x42defe: fn_0042defe(c); return true;
    case 0x42df10: fn_0042df10(c); return true;
    case 0x42df2a: fn_0042df2a(c); return true;
    case 0x42df31: fn_0042df31(c); return true;
    case 0x42df35: fn_0042df35(c); return true;
    case 0x42df3b: fn_0042df3b(c); return true;
    case 0x42df41: fn_0042df41(c); return true;
    case 0x42df79: fn_0042df79(c); return true;
    case 0x42df7d: fn_0042df7d(c); return true;
    case 0x42df8a: fn_0042df8a(c); return true;
    case 0x42df90: fn_0042df90(c); return true;
    case 0x42df9e: fn_0042df9e(c); return true;
    case 0x42dfb2: fn_0042dfb2(c); return true;
    case 0x42dfc0: fn_0042dfc0(c); return true;
    case 0x42dfca: fn_0042dfca(c); return true;
    case 0x42dfe1: fn_0042dfe1(c); return true;
    case 0x42dff3: fn_0042dff3(c); return true;
    case 0x42e000: fn_0042e000(c); return true;
    case 0x42e00a: fn_0042e00a(c); return true;
    case 0x42e010: fn_0042e010(c); return true;
    case 0x42e020: fn_0042e020(c); return true;
    case 0x42e02f: fn_0042e02f(c); return true;
    case 0x42e037: fn_0042e037(c); return true;
    case 0x42e03f: fn_0042e03f(c); return true;
    case 0x42e04e: fn_0042e04e(c); return true;
    case 0x42e055: fn_0042e055(c); return true;
    case 0x42e064: fn_0042e064(c); return true;
    case 0x42e06f: fn_0042e06f(c); return true;
    case 0x42e0a1: fn_0042e0a1(c); return true;
    case 0x42e0a8: fn_0042e0a8(c); return true;
    case 0x42e0b2: fn_0042e0b2(c); return true;
    case 0x42e0ba: fn_0042e0ba(c); return true;
    case 0x42e0d9: fn_0042e0d9(c); return true;
    case 0x42e0e1: fn_0042e0e1(c); return true;
    case 0x42e0e6: fn_0042e0e6(c); return true;
    case 0x42e0ed: fn_0042e0ed(c); return true;
    case 0x42e0f6: fn_0042e0f6(c); return true;
    case 0x42e100: fn_0042e100(c); return true;
    case 0x42e107: fn_0042e107(c); return true;
    case 0x42e10d: fn_0042e10d(c); return true;
    case 0x42e110: fn_0042e110(c); return true;
    case 0x42e118: fn_0042e118(c); return true;
    case 0x42e130: fn_0042e130(c); return true;
    case 0x42e137: fn_0042e137(c); return true;
    case 0x42e140: fn_0042e140(c); return true;
    case 0x42e148: fn_0042e148(c); return true;
    case 0x42e158: fn_0042e158(c); return true;
    case 0x42e162: fn_0042e162(c); return true;
    case 0x42e16d: fn_0042e16d(c); return true;
    case 0x42e174: fn_0042e174(c); return true;
    case 0x42e176: fn_0042e176(c); return true;
    case 0x42e17c: fn_0042e17c(c); return true;
    case 0x42e180: fn_0042e180(c); return true;
    case 0x42e184: fn_0042e184(c); return true;
    case 0x42e187: fn_0042e187(c); return true;
    case 0x42e191: fn_0042e191(c); return true;
    case 0x42e198: fn_0042e198(c); return true;
    case 0x42e1a0: fn_0042e1a0(c); return true;
    case 0x42e1b0: fn_0042e1b0(c); return true;
    case 0x42e1bb: fn_0042e1bb(c); return true;
    case 0x42e1c2: fn_0042e1c2(c); return true;
    case 0x42e1c8: fn_0042e1c8(c); return true;
    case 0x42e1ca: fn_0042e1ca(c); return true;
    case 0x42e1cf: fn_0042e1cf(c); return true;
    case 0x42e1db: fn_0042e1db(c); return true;
    case 0x42e1e2: fn_0042e1e2(c); return true;
    case 0x42e1ed: fn_0042e1ed(c); return true;
    case 0x42e1f3: fn_0042e1f3(c); return true;
    case 0x42e203: fn_0042e203(c); return true;
    case 0x42e209: fn_0042e209(c); return true;
    case 0x42e21f: fn_0042e21f(c); return true;
    case 0x42e236: fn_0042e236(c); return true;
    case 0x42e250: fn_0042e250(c); return true;
    case 0x42e259: fn_0042e259(c); return true;
    case 0x42e285: fn_0042e285(c); return true;
    case 0x42e2a1: fn_0042e2a1(c); return true;
    case 0x42e2ba: fn_0042e2ba(c); return true;
    case 0x42e2d0: fn_0042e2d0(c); return true;
    case 0x42e2ed: fn_0042e2ed(c); return true;
    case 0x42e2f3: fn_0042e2f3(c); return true;
    case 0x42e2f9: fn_0042e2f9(c); return true;
    case 0x42e310: fn_0042e310(c); return true;
    case 0x42e330: fn_0042e330(c); return true;
    case 0x42e33f: fn_0042e33f(c); return true;
    case 0x42e346: fn_0042e346(c); return true;
    case 0x42e354: fn_0042e354(c); return true;
    case 0x42e360: fn_0042e360(c); return true;
    case 0x42e367: fn_0042e367(c); return true;
    case 0x42e36e: fn_0042e36e(c); return true;
    case 0x42e37a: fn_0042e37a(c); return true;
    case 0x42e37d: fn_0042e37d(c); return true;
    case 0x42e387: fn_0042e387(c); return true;
    case 0x42e38a: fn_0042e38a(c); return true;
    case 0x42e394: fn_0042e394(c); return true;
    case 0x42e3a0: fn_0042e3a0(c); return true;
    case 0x42e3d2: fn_0042e3d2(c); return true;
    case 0x42e3d9: fn_0042e3d9(c); return true;
    case 0x42e3e8: fn_0042e3e8(c); return true;
    case 0x42e404: fn_0042e404(c); return true;
    case 0x42e406: fn_0042e406(c); return true;
    case 0x42e408: fn_0042e408(c); return true;
    case 0x42e417: fn_0042e417(c); return true;
    case 0x42e424: fn_0042e424(c); return true;
    case 0x42e427: fn_0042e427(c); return true;
    case 0x42e440: fn_0042e440(c); return true;
    case 0x42e447: fn_0042e447(c); return true;
    case 0x42e44f: fn_0042e44f(c); return true;
    case 0x42e460: fn_0042e460(c); return true;
    case 0x42e467: fn_0042e467(c); return true;
    case 0x42e46f: fn_0042e46f(c); return true;
    case 0x42e470: fn_0042e470(c); return true;
    case 0x42e477: fn_0042e477(c); return true;
    case 0x42e487: fn_0042e487(c); return true;
    case 0x42e48e: fn_0042e48e(c); return true;
    case 0x42e495: fn_0042e495(c); return true;
    case 0x42e496: fn_0042e496(c); return true;
    case 0x42e4a0: fn_0042e4a0(c); return true;
    case 0x42e4a7: fn_0042e4a7(c); return true;
    case 0x42e4ad: fn_0042e4ad(c); return true;
    case 0x42e4b4: fn_0042e4b4(c); return true;
    case 0x42e4bd: fn_0042e4bd(c); return true;
    case 0x42e4ca: fn_0042e4ca(c); return true;
    case 0x42e4d2: fn_0042e4d2(c); return true;
    case 0x42e4d7: fn_0042e4d7(c); return true;
    case 0x42e4e4: fn_0042e4e4(c); return true;
    case 0x42e4eb: fn_0042e4eb(c); return true;
    case 0x42e4f2: fn_0042e4f2(c); return true;
    case 0x42e4f9: fn_0042e4f9(c); return true;
    case 0x42e4fe: fn_0042e4fe(c); return true;
    case 0x42e509: fn_0042e509(c); return true;
    case 0x42e510: fn_0042e510(c); return true;
    case 0x42e517: fn_0042e517(c); return true;
    case 0x42e51e: fn_0042e51e(c); return true;
    case 0x42e527: fn_0042e527(c); return true;
    case 0x42e534: fn_0042e534(c); return true;
    case 0x42e53c: fn_0042e53c(c); return true;
    case 0x42e541: fn_0042e541(c); return true;
    case 0x42e548: fn_0042e548(c); return true;
    case 0x42e558: fn_0042e558(c); return true;
    case 0x42e55f: fn_0042e55f(c); return true;
    case 0x42e566: fn_0042e566(c); return true;
    case 0x42e567: fn_0042e567(c); return true;
    case 0x42e56e: fn_0042e56e(c); return true;
    case 0x42e575: fn_0042e575(c); return true;
    case 0x42e57a: fn_0042e57a(c); return true;
    case 0x42e585: fn_0042e585(c); return true;
    case 0x42e590: fn_0042e590(c); return true;
    case 0x42e597: fn_0042e597(c); return true;
    case 0x42e59e: fn_0042e59e(c); return true;
    case 0x42e5a5: fn_0042e5a5(c); return true;
    case 0x42e5b0: fn_0042e5b0(c); return true;
    case 0x42e5be: fn_0042e5be(c); return true;
    case 0x42e5bf: fn_0042e5bf(c); return true;
    case 0x42e5c0: fn_0042e5c0(c); return true;
    case 0x42e5ca: fn_0042e5ca(c); return true;
    case 0x42e5d1: fn_0042e5d1(c); return true;
    case 0x42e5da: fn_0042e5da(c); return true;
    case 0x42e5e7: fn_0042e5e7(c); return true;
    case 0x42e5f4: fn_0042e5f4(c); return true;
    case 0x42e5fc: fn_0042e5fc(c); return true;
    case 0x42e600: fn_0042e600(c); return true;
    case 0x42e607: fn_0042e607(c); return true;
    case 0x42e60b: fn_0042e60b(c); return true;
    case 0x42e610: fn_0042e610(c); return true;
    case 0x42e61a: fn_0042e61a(c); return true;
    case 0x42e62a: fn_0042e62a(c); return true;
    case 0x42e62f: fn_0042e62f(c); return true;
    case 0x42e635: fn_0042e635(c); return true;
    case 0x42e649: fn_0042e649(c); return true;
    case 0x42e64b: fn_0042e64b(c); return true;
    case 0x42e650: fn_0042e650(c); return true;
    case 0x42e656: fn_0042e656(c); return true;
    case 0x42e66b: fn_0042e66b(c); return true;
    case 0x42e679: fn_0042e679(c); return true;
    case 0x42e67a: fn_0042e67a(c); return true;
    case 0x42e681: fn_0042e681(c); return true;
    case 0x42e689: fn_0042e689(c); return true;
    case 0x42e690: fn_0042e690(c); return true;
    case 0x42e6a0: fn_0042e6a0(c); return true;
    case 0x42e6a7: fn_0042e6a7(c); return true;
    case 0x42e6ab: fn_0042e6ab(c); return true;
    case 0x42e6b0: fn_0042e6b0(c); return true;
    case 0x42e6b8: fn_0042e6b8(c); return true;
    case 0x42e6bf: fn_0042e6bf(c); return true;
    case 0x42e6c5: fn_0042e6c5(c); return true;
    case 0x42e6c8: fn_0042e6c8(c); return true;
    case 0x42e6d0: fn_0042e6d0(c); return true;
    case 0x42e6e0: fn_0042e6e0(c); return true;
    case 0x42e6ed: fn_0042e6ed(c); return true;
    case 0x42e6f3: fn_0042e6f3(c); return true;
    case 0x42e6fa: fn_0042e6fa(c); return true;
    case 0x42e701: fn_0042e701(c); return true;
    case 0x42e709: fn_0042e709(c); return true;
    case 0x42e710: fn_0042e710(c); return true;
    case 0x42e71d: fn_0042e71d(c); return true;
    case 0x42e725: fn_0042e725(c); return true;
    case 0x42e72a: fn_0042e72a(c); return true;
    case 0x42e731: fn_0042e731(c); return true;
    case 0x42e741: fn_0042e741(c); return true;
    case 0x42e748: fn_0042e748(c); return true;
    case 0x42e74f: fn_0042e74f(c); return true;
    case 0x42e750: fn_0042e750(c); return true;
    case 0x42e757: fn_0042e757(c); return true;
    case 0x42e765: fn_0042e765(c); return true;
    case 0x42e770: fn_0042e770(c); return true;
    case 0x42e777: fn_0042e777(c); return true;
    case 0x42e77d: fn_0042e77d(c); return true;
    case 0x42e784: fn_0042e784(c); return true;
    case 0x42e790: fn_0042e790(c); return true;
    case 0x42e798: fn_0042e798(c); return true;
    case 0x42e79f: fn_0042e79f(c); return true;
    case 0x42e7a5: fn_0042e7a5(c); return true;
    case 0x42e7a8: fn_0042e7a8(c); return true;
    case 0x42e7b0: fn_0042e7b0(c); return true;
    case 0x42e7b8: fn_0042e7b8(c); return true;
    case 0x42e7bf: fn_0042e7bf(c); return true;
    case 0x42e7c5: fn_0042e7c5(c); return true;
    case 0x42e7c8: fn_0042e7c8(c); return true;
    case 0x42e7d0: fn_0042e7d0(c); return true;
    case 0x42e7d8: fn_0042e7d8(c); return true;
    case 0x42e830: fn_0042e830(c); return true;
    case 0x42e849: fn_0042e849(c); return true;
    case 0x42e873: fn_0042e873(c); return true;
    case 0x42e87c: fn_0042e87c(c); return true;
    case 0x42e88b: fn_0042e88b(c); return true;
    case 0x42e890: fn_0042e890(c); return true;
    case 0x42e89f: fn_0042e89f(c); return true;
    case 0x42e8a6: fn_0042e8a6(c); return true;
    case 0x42e8b6: fn_0042e8b6(c); return true;
    case 0x42e8c8: fn_0042e8c8(c); return true;
    case 0x42e8f8: fn_0042e8f8(c); return true;
    case 0x42e910: fn_0042e910(c); return true;
    case 0x42e91d: fn_0042e91d(c); return true;
    case 0x42e924: fn_0042e924(c); return true;
    case 0x42e937: fn_0042e937(c); return true;
    case 0x42e93b: fn_0042e93b(c); return true;
    case 0x42e942: fn_0042e942(c); return true;
    case 0x42e949: fn_0042e949(c); return true;
    case 0x42e952: fn_0042e952(c); return true;
    case 0x42e957: fn_0042e957(c); return true;
    case 0x42e962: fn_0042e962(c); return true;
    case 0x42e96c: fn_0042e96c(c); return true;
    case 0x42e972: fn_0042e972(c); return true;
    case 0x42e97f: fn_0042e97f(c); return true;
    case 0x42e984: fn_0042e984(c); return true;
    case 0x42e98b: fn_0042e98b(c); return true;
    case 0x42e995: fn_0042e995(c); return true;
    case 0x42e99b: fn_0042e99b(c); return true;
    case 0x42e99e: fn_0042e99e(c); return true;
    case 0x42e9a5: fn_0042e9a5(c); return true;
    case 0x42e9ab: fn_0042e9ab(c); return true;
    case 0x42e9b1: fn_0042e9b1(c); return true;
    case 0x42e9bc: fn_0042e9bc(c); return true;
    case 0x42e9c1: fn_0042e9c1(c); return true;
    case 0x42e9cb: fn_0042e9cb(c); return true;
    case 0x42e9d2: fn_0042e9d2(c); return true;
    case 0x42e9d5: fn_0042e9d5(c); return true;
    case 0x42e9de: fn_0042e9de(c); return true;
    case 0x42e9e8: fn_0042e9e8(c); return true;
    case 0x42e9fa: fn_0042e9fa(c); return true;
    case 0x42e9ff: fn_0042e9ff(c); return true;
    case 0x42ea03: fn_0042ea03(c); return true;
    case 0x42ea10: fn_0042ea10(c); return true;
    case 0x42ea22: fn_0042ea22(c); return true;
    case 0x42ea2f: fn_0042ea2f(c); return true;
    case 0x42ea3f: fn_0042ea3f(c); return true;
    case 0x42ea47: fn_0042ea47(c); return true;
    case 0x42ea55: fn_0042ea55(c); return true;
    case 0x42ea5d: fn_0042ea5d(c); return true;
    case 0x42ea64: fn_0042ea64(c); return true;
    case 0x42ea6e: fn_0042ea6e(c); return true;
    case 0x42ea78: fn_0042ea78(c); return true;
    case 0x42ea80: fn_0042ea80(c); return true;
    case 0x42ea89: fn_0042ea89(c); return true;
    case 0x42ea8f: fn_0042ea8f(c); return true;
    case 0x42eaa0: fn_0042eaa0(c); return true;
    case 0x42eab3: fn_0042eab3(c); return true;
    case 0x42eab8: fn_0042eab8(c); return true;
    case 0x42eac3: fn_0042eac3(c); return true;
    case 0x42eaca: fn_0042eaca(c); return true;
    case 0x42ead1: fn_0042ead1(c); return true;
    case 0x42eae0: fn_0042eae0(c); return true;
    case 0x42eae9: fn_0042eae9(c); return true;
    case 0x42eafb: fn_0042eafb(c); return true;
    case 0x42eaff: fn_0042eaff(c); return true;
    case 0x42eb10: fn_0042eb10(c); return true;
    case 0x42eb1d: fn_0042eb1d(c); return true;
    case 0x42eb22: fn_0042eb22(c); return true;
    case 0x42eb30: fn_0042eb30(c); return true;
    case 0x42eb44: fn_0042eb44(c); return true;
    case 0x42eb50: fn_0042eb50(c); return true;
    case 0x42eb63: fn_0042eb63(c); return true;
    case 0x42eb70: fn_0042eb70(c); return true;
    case 0x42eb83: fn_0042eb83(c); return true;
    case 0x42ec40: fn_0042ec40(c); return true;
    case 0x42ec4b: fn_0042ec4b(c); return true;
    case 0x42ec60: fn_0042ec60(c); return true;
    case 0x42ec6a: fn_0042ec6a(c); return true;
    case 0x42ec71: fn_0042ec71(c); return true;
    case 0x42ec76: fn_0042ec76(c); return true;
    case 0x42ec7f: fn_0042ec7f(c); return true;
    case 0x42ec82: fn_0042ec82(c); return true;
    case 0x42ec8b: fn_0042ec8b(c); return true;
    case 0x42eca0: fn_0042eca0(c); return true;
    case 0x42ecb2: fn_0042ecb2(c); return true;
    case 0x42ecba: fn_0042ecba(c); return true;
    case 0x42ecc9: fn_0042ecc9(c); return true;
    case 0x42ecd0: fn_0042ecd0(c); return true;
    case 0x42ecd9: fn_0042ecd9(c); return true;
    case 0x42ecea: fn_0042ecea(c); return true;
    case 0x42ecf1: fn_0042ecf1(c); return true;
    case 0x42ed02: fn_0042ed02(c); return true;
    case 0x42ed0a: fn_0042ed0a(c); return true;
    case 0x42ed30: fn_0042ed30(c); return true;
    case 0x42ed62: fn_0042ed62(c); return true;
    case 0x42ed69: fn_0042ed69(c); return true;
    case 0x42ed6e: fn_0042ed6e(c); return true;
    case 0x42ed77: fn_0042ed77(c); return true;
    case 0x42ed7a: fn_0042ed7a(c); return true;
    case 0x42ed83: fn_0042ed83(c); return true;
    case 0x42eda3: fn_0042eda3(c); return true;
    case 0x42edc0: fn_0042edc0(c); return true;
    case 0x42ede7: fn_0042ede7(c); return true;
    case 0x42edff: fn_0042edff(c); return true;
    case 0x42ee09: fn_0042ee09(c); return true;
    case 0x42ee14: fn_0042ee14(c); return true;
    case 0x42ee1b: fn_0042ee1b(c); return true;
    case 0x42ee26: fn_0042ee26(c); return true;
    case 0x42ee37: fn_0042ee37(c); return true;
    case 0x42ee50: fn_0042ee50(c); return true;
    case 0x42ee58: fn_0042ee58(c); return true;
    case 0x42ee69: fn_0042ee69(c); return true;
    case 0x42ee80: fn_0042ee80(c); return true;
    case 0x42ee92: fn_0042ee92(c); return true;
    case 0x42ee9a: fn_0042ee9a(c); return true;
    case 0x42ee9f: fn_0042ee9f(c); return true;
    case 0x42eea2: fn_0042eea2(c); return true;
    case 0x42eebd: fn_0042eebd(c); return true;
    case 0x42eee0: fn_0042eee0(c); return true;
    case 0x42eef1: fn_0042eef1(c); return true;
    case 0x42eef7: fn_0042eef7(c); return true;
    case 0x42eefe: fn_0042eefe(c); return true;
    case 0x42ef03: fn_0042ef03(c); return true;
    case 0x42ef06: fn_0042ef06(c); return true;
    case 0x42ef1e: fn_0042ef1e(c); return true;
    case 0x42ef40: fn_0042ef40(c); return true;
    case 0x42ef5b: fn_0042ef5b(c); return true;
    case 0x42ef62: fn_0042ef62(c); return true;
    case 0x42ef66: fn_0042ef66(c); return true;
    case 0x42ef80: fn_0042ef80(c); return true;
    case 0x42ef8a: fn_0042ef8a(c); return true;
    case 0x42ef9a: fn_0042ef9a(c); return true;
    case 0x42efa8: fn_0042efa8(c); return true;
    case 0x42efb8: fn_0042efb8(c); return true;
    case 0x42efd0: fn_0042efd0(c); return true;
    case 0x42efe2: fn_0042efe2(c); return true;
    case 0x42efe8: fn_0042efe8(c); return true;
    case 0x42eff1: fn_0042eff1(c); return true;
    case 0x42eff3: fn_0042eff3(c); return true;
    case 0x42effb: fn_0042effb(c); return true;
    case 0x42efff: fn_0042efff(c); return true;
    case 0x42f003: fn_0042f003(c); return true;
    case 0x42f00c: fn_0042f00c(c); return true;
    case 0x42f011: fn_0042f011(c); return true;
    case 0x42f01a: fn_0042f01a(c); return true;
    case 0x42f022: fn_0042f022(c); return true;
    case 0x42f042: fn_0042f042(c); return true;
    case 0x42f04e: fn_0042f04e(c); return true;
    case 0x42f057: fn_0042f057(c); return true;
    case 0x42f05b: fn_0042f05b(c); return true;
    case 0x42f062: fn_0042f062(c); return true;
    case 0x42f067: fn_0042f067(c); return true;
    case 0x42f06e: fn_0042f06e(c); return true;
    case 0x42f070: fn_0042f070(c); return true;
    case 0x42f076: fn_0042f076(c); return true;
    case 0x42f084: fn_0042f084(c); return true;
    case 0x42f089: fn_0042f089(c); return true;
    case 0x42f08d: fn_0042f08d(c); return true;
    case 0x42f095: fn_0042f095(c); return true;
    case 0x42f0aa: fn_0042f0aa(c); return true;
    case 0x42f0d0: fn_0042f0d0(c); return true;
    case 0x42f0e0: fn_0042f0e0(c); return true;
    case 0x42f0e5: fn_0042f0e5(c); return true;
    case 0x42f0ec: fn_0042f0ec(c); return true;
    case 0x42f0fb: fn_0042f0fb(c); return true;
    case 0x42f103: fn_0042f103(c); return true;
    case 0x42f108: fn_0042f108(c); return true;
    case 0x42f10b: fn_0042f10b(c); return true;
    case 0x42f116: fn_0042f116(c); return true;
    case 0x42f121: fn_0042f121(c); return true;
    case 0x42f12a: fn_0042f12a(c); return true;
    case 0x42f134: fn_0042f134(c); return true;
    case 0x42f13e: fn_0042f13e(c); return true;
    case 0x42f143: fn_0042f143(c); return true;
    case 0x42f150: fn_0042f150(c); return true;
    case 0x42f15a: fn_0042f15a(c); return true;
    case 0x42f164: fn_0042f164(c); return true;
    case 0x42f170: fn_0042f170(c); return true;
    case 0x42f195: fn_0042f195(c); return true;
    case 0x42f203: fn_0042f203(c); return true;
    case 0x42f20a: fn_0042f20a(c); return true;
    case 0x42f217: fn_0042f217(c); return true;
    case 0x42f219: fn_0042f219(c); return true;
    case 0x42f21f: fn_0042f21f(c); return true;
    case 0x42f226: fn_0042f226(c); return true;
    case 0x42f232: fn_0042f232(c); return true;
    case 0x42f249: fn_0042f249(c); return true;
    case 0x42f250: fn_0042f250(c); return true;
    case 0x42f25a: fn_0042f25a(c); return true;
    case 0x42f261: fn_0042f261(c); return true;
    case 0x42f26e: fn_0042f26e(c); return true;
    case 0x42f270: fn_0042f270(c); return true;
    case 0x42f278: fn_0042f278(c); return true;
    case 0x42f27f: fn_0042f27f(c); return true;
    case 0x42f285: fn_0042f285(c); return true;
    case 0x42f288: fn_0042f288(c); return true;
    case 0x42f290: fn_0042f290(c); return true;
    case 0x42f2af: fn_0042f2af(c); return true;
    case 0x42f2b8: fn_0042f2b8(c); return true;
    case 0x42f2c0: fn_0042f2c0(c); return true;
    case 0x42f2da: fn_0042f2da(c); return true;
    case 0x42f2e4: fn_0042f2e4(c); return true;
    case 0x42f2ec: fn_0042f2ec(c); return true;
    case 0x42f2f0: fn_0042f2f0(c); return true;
    case 0x42f2f9: fn_0042f2f9(c); return true;
    case 0x42f2ff: fn_0042f2ff(c); return true;
    case 0x42f30c: fn_0042f30c(c); return true;
    case 0x42f310: fn_0042f310(c); return true;
    case 0x42f319: fn_0042f319(c); return true;
    case 0x42f32a: fn_0042f32a(c); return true;
    case 0x42f32c: fn_0042f32c(c); return true;
    case 0x42f33f: fn_0042f33f(c); return true;
    case 0x42f349: fn_0042f349(c); return true;
    case 0x42f350: fn_0042f350(c); return true;
    case 0x42f362: fn_0042f362(c); return true;
    case 0x42f370: fn_0042f370(c); return true;
    case 0x42f38f: fn_0042f38f(c); return true;
    case 0x42f398: fn_0042f398(c); return true;
    case 0x42f3a0: fn_0042f3a0(c); return true;
    case 0x42f3ba: fn_0042f3ba(c); return true;
    case 0x42f3c4: fn_0042f3c4(c); return true;
    case 0x42f3cc: fn_0042f3cc(c); return true;
    case 0x42f3d0: fn_0042f3d0(c); return true;
    case 0x42f3d9: fn_0042f3d9(c); return true;
    case 0x42f3df: fn_0042f3df(c); return true;
    case 0x42f3ed: fn_0042f3ed(c); return true;
    case 0x42f3f2: fn_0042f3f2(c); return true;
    case 0x42f3f6: fn_0042f3f6(c); return true;
    case 0x42f407: fn_0042f407(c); return true;
    case 0x42f409: fn_0042f409(c); return true;
    case 0x42f41c: fn_0042f41c(c); return true;
    case 0x42f426: fn_0042f426(c); return true;
    case 0x42f42d: fn_0042f42d(c); return true;
    case 0x42f441: fn_0042f441(c); return true;
    case 0x42f450: fn_0042f450(c); return true;
    case 0x42f460: fn_0042f460(c); return true;
    case 0x42f477: fn_0042f477(c); return true;
    case 0x42f485: fn_0042f485(c); return true;
    case 0x42f492: fn_0042f492(c); return true;
    case 0x42f4a0: fn_0042f4a0(c); return true;
    case 0x42f4b3: fn_0042f4b3(c); return true;
    case 0x42f4c1: fn_0042f4c1(c); return true;
    case 0x42f4ce: fn_0042f4ce(c); return true;
    case 0x42f4e4: fn_0042f4e4(c); return true;
    case 0x42f4f7: fn_0042f4f7(c); return true;
    case 0x42f505: fn_0042f505(c); return true;
    case 0x42f512: fn_0042f512(c); return true;
    case 0x42f51a: fn_0042f51a(c); return true;
    case 0x42f520: fn_0042f520(c); return true;
    case 0x42f52b: fn_0042f52b(c); return true;
    case 0x42f53e: fn_0042f53e(c); return true;
    case 0x42f54c: fn_0042f54c(c); return true;
    case 0x42f559: fn_0042f559(c); return true;
    case 0x42f560: fn_0042f560(c); return true;
    case 0x42f56b: fn_0042f56b(c); return true;
    case 0x42f57e: fn_0042f57e(c); return true;
    case 0x42f58c: fn_0042f58c(c); return true;
    case 0x42f599: fn_0042f599(c); return true;
    case 0x42f5a7: fn_0042f5a7(c); return true;
    case 0x42f5ba: fn_0042f5ba(c); return true;
    case 0x42f5c8: fn_0042f5c8(c); return true;
    case 0x42f5d5: fn_0042f5d5(c); return true;
    case 0x42f5e0: fn_0042f5e0(c); return true;
    case 0x42f5e7: fn_0042f5e7(c); return true;
    case 0x42f5f0: fn_0042f5f0(c); return true;
    case 0x42f5fa: fn_0042f5fa(c); return true;
    case 0x42f600: fn_0042f600(c); return true;
    case 0x42f610: fn_0042f610(c); return true;
    case 0x42f615: fn_0042f615(c); return true;
    case 0x42f61c: fn_0042f61c(c); return true;
    case 0x42f623: fn_0042f623(c); return true;
    case 0x42f630: fn_0042f630(c); return true;
    case 0x42f640: fn_0042f640(c); return true;
    case 0x42f650: fn_0042f650(c); return true;
    case 0x42f661: fn_0042f661(c); return true;
    case 0x42f667: fn_0042f667(c); return true;
    case 0x42f67c: fn_0042f67c(c); return true;
    case 0x42f681: fn_0042f681(c); return true;
    case 0x42f686: fn_0042f686(c); return true;
    case 0x42f690: fn_0042f690(c); return true;
    case 0x42f694: fn_0042f694(c); return true;
    case 0x42f69d: fn_0042f69d(c); return true;
    case 0x42f69e: fn_0042f69e(c); return true;
    case 0x42f6a8: fn_0042f6a8(c); return true;
    case 0x42f6ad: fn_0042f6ad(c); return true;
    case 0x42f6b4: fn_0042f6b4(c); return true;
    case 0x42f6bb: fn_0042f6bb(c); return true;
    case 0x42f6d0: fn_0042f6d0(c); return true;
    case 0x42f700: fn_0042f700(c); return true;
    case 0x42f720: fn_0042f720(c); return true;
    case 0x42f750: fn_0042f750(c); return true;
    case 0x42f760: fn_0042f760(c); return true;
    case 0x42f766: fn_0042f766(c); return true;
    case 0x42f769: fn_0042f769(c); return true;
    case 0x42f770: fn_0042f770(c); return true;
    case 0x42f780: fn_0042f780(c); return true;
    case 0x42f786: fn_0042f786(c); return true;
    case 0x42f789: fn_0042f789(c); return true;
    case 0x42f790: fn_0042f790(c); return true;
    case 0x42f79d: fn_0042f79d(c); return true;
    case 0x42f7a8: fn_0042f7a8(c); return true;
    case 0x42f7ad: fn_0042f7ad(c); return true;
    case 0x42f7b2: fn_0042f7b2(c); return true;
    case 0x42f7b9: fn_0042f7b9(c); return true;
    case 0x42f7c7: fn_0042f7c7(c); return true;
    case 0x42f7d2: fn_0042f7d2(c); return true;
    case 0x42f7e2: fn_0042f7e2(c); return true;
    case 0x42f7ef: fn_0042f7ef(c); return true;
    case 0x42f7f7: fn_0042f7f7(c); return true;
    case 0x42f805: fn_0042f805(c); return true;
    case 0x42f808: fn_0042f808(c); return true;
    case 0x42f810: fn_0042f810(c); return true;
    case 0x42f818: fn_0042f818(c); return true;
    case 0x42f81f: fn_0042f81f(c); return true;
    case 0x42f825: fn_0042f825(c); return true;
    case 0x42f828: fn_0042f828(c); return true;
    case 0x42f830: fn_0042f830(c); return true;
    case 0x42f840: fn_0042f840(c); return true;
    case 0x42f851: fn_0042f851(c); return true;
    case 0x42f857: fn_0042f857(c); return true;
    case 0x42f869: fn_0042f869(c); return true;
    case 0x42f87a: fn_0042f87a(c); return true;
    case 0x42f87f: fn_0042f87f(c); return true;
    case 0x42f886: fn_0042f886(c); return true;
    case 0x42f88d: fn_0042f88d(c); return true;
    case 0x42f8a0: fn_0042f8a0(c); return true;
    case 0x42f8b1: fn_0042f8b1(c); return true;
    case 0x42f8b7: fn_0042f8b7(c); return true;
    case 0x42f8c9: fn_0042f8c9(c); return true;
    case 0x42f8d5: fn_0042f8d5(c); return true;
    case 0x42f8da: fn_0042f8da(c); return true;
    case 0x42f8e1: fn_0042f8e1(c); return true;
    case 0x42f8e8: fn_0042f8e8(c); return true;
    case 0x42f8f0: fn_0042f8f0(c); return true;
    case 0x42f8fc: fn_0042f8fc(c); return true;
    case 0x42f903: fn_0042f903(c); return true;
    case 0x42f911: fn_0042f911(c); return true;
    case 0x42f917: fn_0042f917(c); return true;
    case 0x42f92e: fn_0042f92e(c); return true;
    case 0x42f935: fn_0042f935(c); return true;
    case 0x42f93c: fn_0042f93c(c); return true;
    case 0x42f943: fn_0042f943(c); return true;
    case 0x42f950: fn_0042f950(c); return true;
    case 0x42f963: fn_0042f963(c); return true;
    case 0x42f969: fn_0042f969(c); return true;
    case 0x42f981: fn_0042f981(c); return true;
    case 0x42f986: fn_0042f986(c); return true;
    case 0x42f98b: fn_0042f98b(c); return true;
    case 0x42f993: fn_0042f993(c); return true;
    case 0x42f995: fn_0042f995(c); return true;
    case 0x42f99b: fn_0042f99b(c); return true;
    case 0x42f9a0: fn_0042f9a0(c); return true;
    case 0x42f9a9: fn_0042f9a9(c); return true;
    case 0x42f9ad: fn_0042f9ad(c); return true;
    case 0x42f9b2: fn_0042f9b2(c); return true;
    case 0x42f9bd: fn_0042f9bd(c); return true;
    case 0x42f9c5: fn_0042f9c5(c); return true;
    case 0x42f9d0: fn_0042f9d0(c); return true;
    case 0x42f9d6: fn_0042f9d6(c); return true;
    case 0x42f9de: fn_0042f9de(c); return true;
    case 0x42f9e0: fn_0042f9e0(c); return true;
    case 0x42f9e4: fn_0042f9e4(c); return true;
    case 0x42f9ec: fn_0042f9ec(c); return true;
    case 0x42f9f0: fn_0042f9f0(c); return true;
    case 0x42f9f7: fn_0042f9f7(c); return true;
    case 0x42f9fc: fn_0042f9fc(c); return true;
    case 0x42fa03: fn_0042fa03(c); return true;
    case 0x42fa0a: fn_0042fa0a(c); return true;
    case 0x42fa10: fn_0042fa10(c); return true;
    case 0x42fa24: fn_0042fa24(c); return true;
    case 0x42fa2c: fn_0042fa2c(c); return true;
    case 0x42fa34: fn_0042fa34(c); return true;
    case 0x42fa3a: fn_0042fa3a(c); return true;
    case 0x42fa3d: fn_0042fa3d(c); return true;
    case 0x42fa41: fn_0042fa41(c); return true;
    case 0x42fa50: fn_0042fa50(c); return true;
    case 0x42fa55: fn_0042fa55(c); return true;
    case 0x42fa5d: fn_0042fa5d(c); return true;
    case 0x42fa61: fn_0042fa61(c); return true;
    case 0x42fa6e: fn_0042fa6e(c); return true;
    case 0x42fa74: fn_0042fa74(c); return true;
    case 0x42fa8b: fn_0042fa8b(c); return true;
    case 0x42fa92: fn_0042fa92(c); return true;
    case 0x42fa99: fn_0042fa99(c); return true;
    case 0x42faa0: fn_0042faa0(c); return true;
    case 0x42faa4: fn_0042faa4(c); return true;
    case 0x42faaa: fn_0042faaa(c); return true;
    case 0x42faab: fn_0042faab(c); return true;
    case 0x42fac0: fn_0042fac0(c); return true;
    case 0x42fae7: fn_0042fae7(c); return true;
    case 0x42faf4: fn_0042faf4(c); return true;
    case 0x42fafb: fn_0042fafb(c); return true;
    case 0x42fb04: fn_0042fb04(c); return true;
    case 0x42fb0d: fn_0042fb0d(c); return true;
    case 0x42fb24: fn_0042fb24(c); return true;
    case 0x42fb2c: fn_0042fb2c(c); return true;
    case 0x42fb34: fn_0042fb34(c); return true;
    case 0x42fb40: fn_0042fb40(c); return true;
    case 0x42fb71: fn_0042fb71(c); return true;
    case 0x42fb83: fn_0042fb83(c); return true;
    case 0x42fb88: fn_0042fb88(c); return true;
    case 0x42fb90: fn_0042fb90(c); return true;
    case 0x42fba3: fn_0042fba3(c); return true;
    case 0x42fba8: fn_0042fba8(c); return true;
    case 0x42fbb2: fn_0042fbb2(c); return true;
    case 0x42fbb9: fn_0042fbb9(c); return true;
    case 0x42fbc6: fn_0042fbc6(c); return true;
    case 0x42fbcc: fn_0042fbcc(c); return true;
    case 0x42fbe3: fn_0042fbe3(c); return true;
    case 0x42fbec: fn_0042fbec(c); return true;
    case 0x42fbf3: fn_0042fbf3(c); return true;
    case 0x42fbfa: fn_0042fbfa(c); return true;
    case 0x42fc02: fn_0042fc02(c); return true;
    case 0x42fc0e: fn_0042fc0e(c); return true;
    case 0x42fc18: fn_0042fc18(c); return true;
    case 0x42fc35: fn_0042fc35(c); return true;
    case 0x42fc38: fn_0042fc38(c); return true;
    case 0x42fc49: fn_0042fc49(c); return true;
    case 0x42fc60: fn_0042fc60(c); return true;
    case 0x42fc68: fn_0042fc68(c); return true;
    case 0x42fc71: fn_0042fc71(c); return true;
    case 0x42fc7e: fn_0042fc7e(c); return true;
    case 0x42fc8b: fn_0042fc8b(c); return true;
    case 0x42fc95: fn_0042fc95(c); return true;
    case 0x42fca5: fn_0042fca5(c); return true;
    case 0x42fcb3: fn_0042fcb3(c); return true;
    case 0x42fcbd: fn_0042fcbd(c); return true;
    case 0x42fcc1: fn_0042fcc1(c); return true;
    case 0x42fcc9: fn_0042fcc9(c); return true;
    case 0x42fcd1: fn_0042fcd1(c); return true;
    case 0x42fcd5: fn_0042fcd5(c); return true;
    case 0x42fcd9: fn_0042fcd9(c); return true;
    case 0x42fce2: fn_0042fce2(c); return true;
    case 0x42fcea: fn_0042fcea(c); return true;
    case 0x42fcf7: fn_0042fcf7(c); return true;
    case 0x42fcfd: fn_0042fcfd(c); return true;
    case 0x42fd0b: fn_0042fd0b(c); return true;
    case 0x42fd17: fn_0042fd17(c); return true;
    case 0x42fd1c: fn_0042fd1c(c); return true;
    case 0x42fd23: fn_0042fd23(c); return true;
    case 0x42fd2a: fn_0042fd2a(c); return true;
    case 0x42fd2e: fn_0042fd2e(c); return true;
    case 0x42fd38: fn_0042fd38(c); return true;
    case 0x42fd55: fn_0042fd55(c); return true;
    case 0x42fd58: fn_0042fd58(c); return true;
    case 0x42fd62: fn_0042fd62(c); return true;
    case 0x42fd6e: fn_0042fd6e(c); return true;
    case 0x42fd71: fn_0042fd71(c); return true;
    case 0x42fd90: fn_0042fd90(c); return true;
    case 0x42fda3: fn_0042fda3(c); return true;
    case 0x42fda9: fn_0042fda9(c); return true;
    case 0x42fdc1: fn_0042fdc1(c); return true;
    case 0x42fdc6: fn_0042fdc6(c); return true;
    case 0x42fdcb: fn_0042fdcb(c); return true;
    case 0x42fdd3: fn_0042fdd3(c); return true;
    case 0x42fdd5: fn_0042fdd5(c); return true;
    case 0x42fddb: fn_0042fddb(c); return true;
    case 0x42fde0: fn_0042fde0(c); return true;
    case 0x42fde9: fn_0042fde9(c); return true;
    case 0x42fded: fn_0042fded(c); return true;
    case 0x42fdf2: fn_0042fdf2(c); return true;
    case 0x42fdfd: fn_0042fdfd(c); return true;
    case 0x42fe05: fn_0042fe05(c); return true;
    case 0x42fe10: fn_0042fe10(c); return true;
    case 0x42fe16: fn_0042fe16(c); return true;
    case 0x42fe1e: fn_0042fe1e(c); return true;
    case 0x42fe20: fn_0042fe20(c); return true;
    case 0x42fe24: fn_0042fe24(c); return true;
    case 0x42fe2c: fn_0042fe2c(c); return true;
    case 0x42fe30: fn_0042fe30(c); return true;
    case 0x42fe37: fn_0042fe37(c); return true;
    case 0x42fe3c: fn_0042fe3c(c); return true;
    case 0x42fe43: fn_0042fe43(c); return true;
    case 0x42fe4a: fn_0042fe4a(c); return true;
    case 0x42fe50: fn_0042fe50(c); return true;
    case 0x42fe6f: fn_0042fe6f(c); return true;
    case 0x42fe75: fn_0042fe75(c); return true;
    case 0x42fe8e: fn_0042fe8e(c); return true;
    case 0x42fe93: fn_0042fe93(c); return true;
    case 0x42fe98: fn_0042fe98(c); return true;
    case 0x42fea0: fn_0042fea0(c); return true;
    case 0x42fea2: fn_0042fea2(c); return true;
    case 0x42feac: fn_0042feac(c); return true;
    case 0x42feb0: fn_0042feb0(c); return true;
    case 0x42feb9: fn_0042feb9(c); return true;
    case 0x42febd: fn_0042febd(c); return true;
    case 0x42fec2: fn_0042fec2(c); return true;
    case 0x42fecd: fn_0042fecd(c); return true;
    case 0x42fed5: fn_0042fed5(c); return true;
    case 0x42fee0: fn_0042fee0(c); return true;
    case 0x42fee6: fn_0042fee6(c); return true;
    case 0x42feee: fn_0042feee(c); return true;
    case 0x42fef0: fn_0042fef0(c); return true;
    case 0x42fefd: fn_0042fefd(c); return true;
    case 0x42ff03: fn_0042ff03(c); return true;
    case 0x42ff1b: fn_0042ff1b(c); return true;
    case 0x42ff22: fn_0042ff22(c); return true;
    case 0x42ff29: fn_0042ff29(c); return true;
    case 0x42ff2d: fn_0042ff2d(c); return true;
    case 0x42ff35: fn_0042ff35(c); return true;
    case 0x42ff37: fn_0042ff37(c); return true;
    case 0x42ff3c: fn_0042ff3c(c); return true;
    case 0x42ff40: fn_0042ff40(c); return true;
    case 0x42ff45: fn_0042ff45(c); return true;
    case 0x42ff4c: fn_0042ff4c(c); return true;
    case 0x42ff53: fn_0042ff53(c); return true;
    case 0x42ff60: fn_0042ff60(c); return true;
    case 0x42ff71: fn_0042ff71(c); return true;
    case 0x42ff77: fn_0042ff77(c); return true;
    case 0x42ff8c: fn_0042ff8c(c); return true;
    case 0x42ff91: fn_0042ff91(c); return true;
    case 0x42ffa0: fn_0042ffa0(c); return true;
    case 0x42ffa9: fn_0042ffa9(c); return true;
    case 0x42ffb0: fn_0042ffb0(c); return true;
    case 0x42ffb4: fn_0042ffb4(c); return true;
    case 0x42ffb8: fn_0042ffb8(c); return true;
    case 0x42ffba: fn_0042ffba(c); return true;
    case 0x42ffc5: fn_0042ffc5(c); return true;
    case 0x42ffca: fn_0042ffca(c); return true;
    case 0x42ffd1: fn_0042ffd1(c); return true;
    case 0x42ffd8: fn_0042ffd8(c); return true;
    case 0x42ffe0: fn_0042ffe0(c); return true;
    case 0x42fff1: fn_0042fff1(c); return true;
    case 0x42fff7: fn_0042fff7(c); return true;
    default: return false;
    }
}
