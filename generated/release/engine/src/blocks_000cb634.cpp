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
__attribute__((noinline)) void fn_004cb634(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 004cb634 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 004cb638 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb639 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb63a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x84u);  /* 004cb63b LEA ECX,dword ptr [ESP + 0x84] */
    {   /* 004cb642 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x78u));  /* 004cb643 MOV ECX,dword ptr [ESP + 0x78] */
    {   /* 004cb647 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x78u));  /* 004cb648 MOV EAX,dword ptr [ESP + 0x78] */
    {   /* 004cb64c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb64d SUB ESP,0xc */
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
    c->r[2] = c->r[4];  /* 004cb650 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 004cb652 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x90u));  /* 004cb654 MOV EAX,dword ptr [ESP + 0x90] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 004cb65b MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 004cb65e MOV dword ptr [EDX + 0x8],EAX */
    c->r[2] = rd32((c->r[4] + 0x7cu));  /* 004cb661 MOV EDX,dword ptr [ESP + 0x7c] */
    c->r[0] = rd32((c->r[4] + 0x80u));  /* 004cb665 MOV EAX,dword ptr [ESP + 0x80] */
    {   /* 004cb66c SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 004cb66f MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 004cb671 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x90u));  /* 004cb673 MOV EDX,dword ptr [ESP + 0x90] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 004cb67a MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 004cb67d MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = rd32((c->r[4] + 0x48u));  /* 004cb680 MOV ECX,dword ptr [ESP + 0x48] */
    {   /* 004cb684 CALL 0x4c76c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cb689u);
        recomp_call(c, 0x4c76c0u);
    }
    c->eip = 0x4cb684u; recomp_jump(c, 0x4cb689u); return;
}
__attribute__((noinline)) void fn_004cb689(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadb188u);  /* 004cb689 MOV ECX,dword ptr [0xadb188] */
    {   /* 004cb68f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb691 CALL 0x5287d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cb696u);
        recomp_call(c, 0x5287d0u);
    }
    c->eip = 0x4cb691u; recomp_jump(c, 0x4cb696u); return;
}
__attribute__((noinline)) void fn_004cb696(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(0xa0254cu));  /* 004cb696 MOV dword ptr [ESP + 0x38],0xa0254c */
    c->r[6] = rd32((c->r[4] + 0x3cu));  /* 004cb69e MOV ESI,dword ptr [ESP + 0x3c] */
    {   /* 004cb6a2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x50u), (uint32_t)(0x2u));  /* 004cb6a4 MOV dword ptr [ESP + 0x50],0x2 */
    if (c->eflags_zf) { c->eip = 0x4cb6acu; recomp_jump(c, 0x4cb6c4u); return; }  /* 004cb6ac JE 0x4cb6c4 */
    c->eip = 0x4cb6acu; recomp_jump(c, 0x4cb6aeu); return;
}
__attribute__((noinline)) void fn_004cb6ae(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 004cb6ae MOV EDI,EDI */
    c->eip = 0x4cb6aeu; recomp_jump(c, 0x4cb6b0u); return;
}
__attribute__((noinline)) void fn_004cb6b0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004cb6b0 MOV EAX,ESI */
    c->r[6] = rd32(c->r[6]);  /* 004cb6b2 MOV ESI,dword ptr [ESI] */
    {   /* 004cb6b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 004cb6b5 MOV EAX,dword ptr [ESP + 0x3c] */
    c->r[1] = (c->r[4] + 0x3cu);  /* 004cb6b9 LEA ECX,dword ptr [ESP + 0x3c] */
    {   /* 004cb6bd CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4cb6c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4cb6bdu; recomp_jump(c, 0x4cb6c0u); return;
}
__attribute__((noinline)) void fn_004cb6c0(X86 *RECOMP_CTX c) {
    {   /* 004cb6c0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cb6c2u; recomp_jump(c, 0x4cb6b0u); return; }  /* 004cb6c2 JNE 0x4cb6b0 */
    c->eip = 0x4cb6c2u; recomp_jump(c, 0x4cb6c4u); return;
}
__attribute__((noinline)) void fn_004cb6c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x48u));  /* 004cb6c4 MOV ECX,dword ptr [ESP + 0x48] */
    {   /* 004cb6c8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004cb6c9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004cb6ca POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004cb6cb MOV dword ptr FS:[0x0],ECX */
    {   /* 004cb6d2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004cb6d3 ADD ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 004cb6d6 RET 0x28 */
}
__attribute__((noinline)) void fn_004cb6e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 004cb6e0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004cb6e6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb6e8 PUSH 0x97b248 */
        uint32_t v_ = 0x97b248u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb6ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004cb6ee MOV dword ptr FS:[0x0],ESP */
    {   /* 004cb6f5 SUB ESP,0x1c */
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
    {   /* 004cb6f8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x30u));  /* 004cb6f9 MOV EBP,dword ptr [ESP + 0x30] */
    {   /* 004cb6fd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb6fe XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cb700 CMP EBP,ESI */
        uint32_t a_ = c->r[5], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cb702u; recomp_jump(c, 0x4cb70fu); return; }  /* 004cb702 JE 0x4cb70f */
    c->eip = 0x4cb702u; recomp_jump(c, 0x4cb704u); return;
}
__attribute__((noinline)) void fn_004cb704(X86 *RECOMP_CTX c) {
    {   /* 004cb704 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004cb705 MOV ECX,0xadb200 */
    {   /* 004cb70a CALL 0x48f9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cb70fu);
        recomp_call(c, 0x48f9d0u);
    }
    c->eip = 0x4cb70au; recomp_jump(c, 0x4cb70fu); return;
}
__attribute__((noinline)) void fn_004cb70f(X86 *RECOMP_CTX c) {
    {   /* 004cb70f TEST byte ptr [0xadb418],0x1 */
        uint32_t r_ = (rd8(0xadb418u) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cb716u; recomp_jump(c, 0x4cb750u); return; }  /* 004cb716 JNE 0x4cb750 */
    c->eip = 0x4cb716u; recomp_jump(c, 0x4cb718u); return;
}
__attribute__((noinline)) void fn_004cb718(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadb418u);  /* 004cb718 MOV EDX,dword ptr [0xadb418] */
    {   /* 004cb71e OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cb721 PUSH 0x9e0790 */
        uint32_t v_ = 0x9e0790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xadb418u, (uint32_t)(c->r[2]));  /* 004cb726 MOV dword ptr [0xadb418],EDX */
    wr32(0xadb414u, (uint32_t)(c->r[6]));  /* 004cb72c MOV dword ptr [0xadb414],ESI */
    wr32(0xadb40cu, (uint32_t)(c->r[6]));  /* 004cb732 MOV dword ptr [0xadb40c],ESI */
    wr32(0xadb410u, (uint32_t)(c->r[6]));  /* 004cb738 MOV dword ptr [0xadb410],ESI */
    wr32(0xadb408u, (uint32_t)(0xa027fcu));  /* 004cb73e MOV dword ptr [0xadb408],0xa027fc */
    {   /* 004cb748 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x4cb74du);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x4cb748u; recomp_jump(c, 0x4cb74du); return;
}
__attribute__((noinline)) void fn_004cb74d(X86 *RECOMP_CTX c) {
    {   /* 004cb74d ADD ESP,0x4 */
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
    c->eip = 0x4cb74du; recomp_jump(c, 0x4cb750u); return;
}
__attribute__((noinline)) void fn_004cb750(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xadb418u)) & 0xffu);  /* 004cb750 MOV CL,byte ptr [0xadb418] */
    c->r[0] = 0x2u;  /* 004cb756 MOV EAX,0x2 */
    {   /* 004cb75b TEST AL,CL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cb75du; recomp_jump(c, 0x4cb765u); return; }  /* 004cb75d JNE 0x4cb765 */
    c->eip = 0x4cb75du; recomp_jump(c, 0x4cb75fu); return;
}
__attribute__((noinline)) void fn_004cb75f(X86 *RECOMP_CTX c) {
    {   /* 004cb75f OR dword ptr [0xadb418],EAX */
        uint32_t ad_ = 0xadb418u;
        uint32_t r_ = (rd32(ad_) | c->r[0]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4cb75fu; recomp_jump(c, 0x4cb765u); return;
}
__attribute__((noinline)) void fn_004cb765(X86 *RECOMP_CTX c) {
    {   /* 004cb765 CMP dword ptr [0xadb404],ESI */
        uint32_t ad_ = 0xadb404u;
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
    wr8((c->r[4] + 0xbu), (uint8_t)(0x0u));  /* 004cb76b MOV byte ptr [ESP + 0xb],0x0 */
    if (!c->eflags_zf) { c->eip = 0x4cb770u; recomp_jump(c, 0x4cb7a4u); return; }  /* 004cb770 JNE 0x4cb7a4 */
    c->eip = 0x4cb770u; recomp_jump(c, 0x4cb772u); return;
}
__attribute__((noinline)) void fn_004cb772(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 004cb772 MOV EAX,dword ptr [0xb482d0] */
    c->r[1] = rd32(0xb482d4u);  /* 004cb777 MOV ECX,dword ptr [0xb482d4] */
    c->r[2] = rd32(0xb482d8u);  /* 004cb77d MOV EDX,dword ptr [0xb482d8] */
    wr32(0xadb3f8u, (uint32_t)(c->r[0]));  /* 004cb783 MOV dword ptr [0xadb3f8],EAX */
    wr32(0xadb3fcu, (uint32_t)(c->r[1]));  /* 004cb788 MOV dword ptr [0xadb3fc],ECX */
    wr32(0xadb400u, (uint32_t)(c->r[2]));  /* 004cb78e MOV dword ptr [0xadb400],EDX */
    wr32(0xadb3f4u, (uint32_t)(c->r[6]));  /* 004cb794 MOV dword ptr [0xadb3f4],ESI */
    wr32(0xab5338u, (uint32_t)(0x7f7fffffu));  /* 004cb79a MOV dword ptr [0xab5338],0x7f7fffff */
    c->eip = 0x4cb79au; recomp_jump(c, 0x4cb7a4u); return;
}
__attribute__((noinline)) void fn_004cb7a4(X86 *RECOMP_CTX c) {
    {   /* 004cb7a4 CMP EBP,ESI */
        uint32_t a_ = c->r[5], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cb7a6u; recomp_jump(c, 0x4cbb8du); return; }  /* 004cb7a6 JE 0x4cbb8d */
    c->eip = 0x4cb7a6u; recomp_jump(c, 0x4cb7acu); return;
}
__attribute__((noinline)) void fn_004cb7ac(X86 *RECOMP_CTX c) {
    {   /* 004cb7ac CMP dword ptr [ESP + 0x48],ESI */
        uint32_t ad_ = (c->r[4] + 0x48u);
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
    if (c->eflags_zf) { c->eip = 0x4cb7b0u; recomp_jump(c, 0x4cbb8du); return; }  /* 004cb7b0 JE 0x4cbb8d */
    c->eip = 0x4cb7b0u; recomp_jump(c, 0x4cb7b6u); return;
}
__attribute__((noinline)) void fn_004cb7b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadb408u);  /* 004cb7b6 MOV EAX,dword ptr [0xadb408] */
    {   /* 004cb7bb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xadb404u);  /* 004cb7bc MOV EDI,dword ptr [0xadb404] */
    {   /* 004cb7c2 INC EDI */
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
    c->r[1] = 0xadb408u;  /* 004cb7c3 MOV ECX,0xadb408 */
    wr32(0xadb404u, (uint32_t)(c->r[7]));  /* 004cb7c8 MOV dword ptr [0xadb404],EDI */
    {   /* 004cb7ce CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4cb7d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4cb7ceu; recomp_jump(c, 0x4cb7d1u); return;
}
__attribute__((noinline)) void fn_004cb7d1(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[5]));  /* 004cb7d1 MOV dword ptr [EAX + 0x8],EBP */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 004cb7d4 MOV dword ptr [EAX],ESI */
    c->r[1] = rd32(0xadb410u);  /* 004cb7d6 MOV ECX,dword ptr [0xadb410] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 004cb7dc MOV dword ptr [EAX + 0x4],ECX */
    c->r[1] = rd32(0xadb410u);  /* 004cb7df MOV ECX,dword ptr [0xadb410] */
    {   /* 004cb7e5 CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cb7e7u; recomp_jump(c, 0x4cb7edu); return; }  /* 004cb7e7 JE 0x4cb7ed */
    c->eip = 0x4cb7e7u; recomp_jump(c, 0x4cb7e9u); return;
}
__attribute__((noinline)) void fn_004cb7e9(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 004cb7e9 MOV dword ptr [ECX],EAX */
    c->eip = 0x4cb7ebu; recomp_jump(c, 0x4cb7f2u); return;  /* 004cb7eb JMP 0x4cb7f2 */
}
__attribute__((noinline)) void fn_004cb7ed(X86 *RECOMP_CTX c) {
    wr32(0xadb40cu, (uint32_t)(c->r[0]));  /* 004cb7ed MOV dword ptr [0xadb40c],EAX */
    c->eip = 0x4cb7edu; recomp_jump(c, 0x4cb7f2u); return;
}
__attribute__((noinline)) void fn_004cb7f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadb414u);  /* 004cb7f2 MOV ECX,dword ptr [0xadb414] */
    {   /* 004cb7f8 INC ECX */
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
    {   /* 004cb7f9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xadb410u, (uint32_t)(c->r[0]));  /* 004cb7fa MOV dword ptr [0xadb410],EAX */
    wr32(0xadb414u, (uint32_t)(c->r[1]));  /* 004cb7ff MOV dword ptr [0xadb414],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[6]));  /* 004cb805 MOV dword ptr [ESP + 0x28],ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 004cb809 MOV dword ptr [ESP + 0x20],ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 004cb80d MOV dword ptr [ESP + 0x24],ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xa0280cu));  /* 004cb811 MOV dword ptr [ESP + 0x1c],0xa0280c */
    c->r[3] = (c->r[5] + 0x48u);  /* 004cb819 LEA EBX,dword ptr [EBP + 0x48] */
    {   /* 004cb81c CMP EBX,ESI */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 004cb81e MOV dword ptr [ESP + 0x34],ESI */
    if (c->eflags_zf) { c->eip = 0x4cb822u; recomp_jump(c, 0x4cba69u); return; }  /* 004cb822 JE 0x4cba69 */
    c->eip = 0x4cb822u; recomp_jump(c, 0x4cb828u); return;
}
__attribute__((noinline)) void fn_004cb828(X86 *RECOMP_CTX c) {
    c->eip = 0x4cb828u; recomp_jump(c, 0x4cb830u); return;  /* 004cb828 JMP 0x4cb830 */
}
__attribute__((noinline)) void fn_004cb830(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 004cb830 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 004cb834 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cb836u; recomp_jump(c, 0x4cba69u); return; }  /* 004cb836 JNE 0x4cba69 */
    c->eip = 0x4cb836u; recomp_jump(c, 0x4cb83cu); return;
}
__attribute__((noinline)) void fn_004cb83c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 004cb83c MOV ESI,dword ptr [EBX] */
    {   /* 004cb83e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 004cb840 MOV EBX,dword ptr [EBX + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 004cb843 MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x4cb847u; recomp_jump(c, 0x4cba5bu); return; }  /* 004cb847 JE 0x4cba5b */
    c->eip = 0x4cb847u; recomp_jump(c, 0x4cb84du); return;
}
__attribute__((noinline)) void fn_004cb84d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb12cu));  /* 004cb84d FLD float ptr [0x9fb12c] */
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 004cb853 FLD float ptr [ESP + 0x44] */
    {   /* 004cb857 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004cb859 FNSTSW AX */
    {   /* 004cb85b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4cb85eu; recomp_jump(c, 0x4cb885u); return; }  /* 004cb85e JNP 0x4cb885 */
    c->eip = 0x4cb85eu; recomp_jump(c, 0x4cb860u); return;
}
__attribute__((noinline)) void fn_004cb860(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 004cb860 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 004cb864 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 004cb868 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[6]);  /* 004cb869 MOV EDX,dword ptr [ESI] */
    {   /* 004cb86b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004cb86c MOV ECX,ESI */
    {   /* 004cb86e CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4cb874u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4cb86eu; recomp_jump(c, 0x4cb874u); return;
}
__attribute__((noinline)) void fn_004cb874(X86 *RECOMP_CTX c) {
    {   /* 004cb874 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb875 CALL 0x479280 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cb87au);
        recomp_call(c, 0x479280u);
    }
    c->eip = 0x4cb875u; recomp_jump(c, 0x4cb87au); return;
}
__attribute__((noinline)) void fn_004cb87a(X86 *RECOMP_CTX c) {
    {   /* 004cb87a ADD ESP,0xc */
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
    {   /* 004cb87d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4cb87fu; recomp_jump(c, 0x4cba5bu); return; }  /* 004cb87f JGE 0x4cba5b */
    c->eip = 0x4cb87fu; recomp_jump(c, 0x4cb885u); return;
}
__attribute__((noinline)) void fn_004cb885(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb12cu));  /* 004cb885 FLD float ptr [0x9fb12c] */
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 004cb88b FLD float ptr [ESP + 0x4c] */
    {   /* 004cb88f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004cb891 FNSTSW AX */
    {   /* 004cb893 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4cb896u; recomp_jump(c, 0x4cb8e0u); return; }  /* 004cb896 JNP 0x4cb8e0 */
    c->eip = 0x4cb896u; recomp_jump(c, 0x4cb898u); return;
}
__attribute__((noinline)) void fn_004cb898(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 004cb898 FLD float ptr [ESP + 0x4c] */
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 004cb89c FLD float ptr [ESP + 0x44] */
    {   /* 004cb8a0 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004cb8a2 FNSTSW AX */
    {   /* 004cb8a4 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4cb8a7u; recomp_jump(c, 0x4cb8bbu); return; }  /* 004cb8a7 JP 0x4cb8bb */
    c->eip = 0x4cb8a7u; recomp_jump(c, 0x4cb8a9u); return;
}
__attribute__((noinline)) void fn_004cb8a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 004cb8a9 MOV EAX,dword ptr [ESP + 0x48] */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 004cb8ad MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 004cb8b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb8b2 CALL 0x538ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cb8b7u);
        recomp_call(c, 0x538ec0u);
    }
    c->eip = 0x4cb8b2u; recomp_jump(c, 0x4cb8b7u); return;
}
__attribute__((noinline)) void fn_004cb8b7(X86 *RECOMP_CTX c) {
    {   /* 004cb8b7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cb8b9u; recomp_jump(c, 0x4cb8e0u); return; }  /* 004cb8b9 JNE 0x4cb8e0 */
    c->eip = 0x4cb8b9u; recomp_jump(c, 0x4cb8bbu); return;
}
__attribute__((noinline)) void fn_004cb8bb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 004cb8bb MOV ECX,dword ptr [ESP + 0x4c] */
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 004cb8bf MOV EDX,dword ptr [ESP + 0x48] */
    c->r[0] = rd32(c->r[6]);  /* 004cb8c3 MOV EAX,dword ptr [ESI] */
    {   /* 004cb8c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb8c6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004cb8c7 MOV ECX,ESI */
    {   /* 004cb8c9 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4cb8cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4cb8c9u; recomp_jump(c, 0x4cb8cfu); return;
}
__attribute__((noinline)) void fn_004cb8cf(X86 *RECOMP_CTX c) {
    {   /* 004cb8cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb8d0 CALL 0x479280 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cb8d5u);
        recomp_call(c, 0x479280u);
    }
    c->eip = 0x4cb8d0u; recomp_jump(c, 0x4cb8d5u); return;
}
__attribute__((noinline)) void fn_004cb8d5(X86 *RECOMP_CTX c) {
    {   /* 004cb8d5 ADD ESP,0xc */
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
    {   /* 004cb8d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4cb8dau; recomp_jump(c, 0x4cba5bu); return; }  /* 004cb8da JGE 0x4cba5b */
    c->eip = 0x4cb8dau; recomp_jump(c, 0x4cb8e0u); return;
}
__attribute__((noinline)) void fn_004cb8e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 004cb8e0 MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 004cb8e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb8e5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cb8e6 CALL dword ptr [ESP + 0x58] */
        uint32_t t_ = rd32((c->r[4] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x4cb8eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4cb8e6u; recomp_jump(c, 0x4cb8eau); return;
}
__attribute__((noinline)) void fn_004cb8ea(X86 *RECOMP_CTX c) {
    {   /* 004cb8ea ADD ESP,0x8 */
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
    {   /* 004cb8ed TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cb8efu; recomp_jump(c, 0x4cb8f6u); return; }  /* 004cb8ef JE 0x4cb8f6 */
    c->eip = 0x4cb8efu; recomp_jump(c, 0x4cb8f1u); return;
}
__attribute__((noinline)) void fn_004cb8f1(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 004cb8f1 MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x4cb8f1u; recomp_jump(c, 0x4cb8f6u); return;
}
__attribute__((noinline)) void fn_004cb8f6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004cb8f6 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004cb8f8 MOV ECX,ESI */
    {   /* 004cb8fa CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4cb900u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4cb8fau; recomp_jump(c, 0x4cb900u); return;
}
__attribute__((noinline)) void fn_004cb900(X86 *RECOMP_CTX c) {
    {   /* 004cb900 CMP byte ptr [EAX + 0x4],0x18 */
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
    if (!c->eflags_zf) { c->eip = 0x4cb904u; recomp_jump(c, 0x4cba5bu); return; }  /* 004cb904 JNE 0x4cba5b */
    c->eip = 0x4cb904u; recomp_jump(c, 0x4cb90au); return;
}
__attribute__((noinline)) void fn_004cb90a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004cb90a MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004cb90c MOV ECX,ESI */
    {   /* 004cb90e CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4cb914u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4cb90eu; recomp_jump(c, 0x4cb914u); return;
}
__attribute__((noinline)) void fn_004cb914(X86 *RECOMP_CTX c) {
    {   /* 004cb914 CMP EAX,dword ptr [0xadb48c] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadb48cu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cb91au; recomp_jump(c, 0x4cba5bu); return; }  /* 004cb91a JE 0x4cba5b */
    c->eip = 0x4cb91au; recomp_jump(c, 0x4cb920u); return;
}
__attribute__((noinline)) void fn_004cb920(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004cb920 MOV ECX,ESI */
    {   /* 004cb922 CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cb927u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x4cb922u; recomp_jump(c, 0x4cb927u); return;
}
__attribute__((noinline)) void fn_004cb927(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004cb927 MOV EDI,EAX */
    {   /* 004cb929 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cb92bu; recomp_jump(c, 0x4cba5bu); return; }  /* 004cb92b JE 0x4cba5b */
    c->eip = 0x4cb92bu; recomp_jump(c, 0x4cb931u); return;
}
__attribute__((noinline)) void fn_004cb931(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004cb931 MOV ECX,EDI */
    {   /* 004cb933 CALL 0x429d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cb938u);
        recomp_call(c, 0x429d70u);
    }
    c->eip = 0x4cb933u; recomp_jump(c, 0x4cb938u); return;
}
__attribute__((noinline)) void fn_004cb938(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004cb938 MOV ECX,EDI */
    c->r[5] = c->r[0];  /* 004cb93a MOV EBP,EAX */
    {   /* 004cb93c CALL 0x429d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cb941u);
        recomp_call(c, 0x429d60u);
    }
    c->eip = 0x4cb93cu; recomp_jump(c, 0x4cb941u); return;
}
__attribute__((noinline)) void fn_004cb941(X86 *RECOMP_CTX c) {
    {   /* 004cb941 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cb943u; recomp_jump(c, 0x4cb94du); return; }  /* 004cb943 JE 0x4cb94d */
    c->eip = 0x4cb943u; recomp_jump(c, 0x4cb945u); return;
}
__attribute__((noinline)) void fn_004cb945(X86 *RECOMP_CTX c) {
    {   /* 004cb945 TEST byte ptr [EAX + 0x24],0x1 */
        uint32_t r_ = (rd8((c->r[0] + 0x24u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cb949u; recomp_jump(c, 0x4cb94du); return; }  /* 004cb949 JNE 0x4cb94d */
    c->eip = 0x4cb949u; recomp_jump(c, 0x4cb94bu); return;
}
bool unit_004cb634(X86* c, uint32_t va) {
    switch (va) {
    case 0x4cb634: fn_004cb634(c); return true;
    case 0x4cb689: fn_004cb689(c); return true;
    case 0x4cb696: fn_004cb696(c); return true;
    case 0x4cb6ae: fn_004cb6ae(c); return true;
    case 0x4cb6b0: fn_004cb6b0(c); return true;
    case 0x4cb6c0: fn_004cb6c0(c); return true;
    case 0x4cb6c4: fn_004cb6c4(c); return true;
    case 0x4cb6e0: fn_004cb6e0(c); return true;
    case 0x4cb704: fn_004cb704(c); return true;
    case 0x4cb70f: fn_004cb70f(c); return true;
    case 0x4cb718: fn_004cb718(c); return true;
    case 0x4cb74d: fn_004cb74d(c); return true;
    case 0x4cb750: fn_004cb750(c); return true;
    case 0x4cb75f: fn_004cb75f(c); return true;
    case 0x4cb765: fn_004cb765(c); return true;
    case 0x4cb772: fn_004cb772(c); return true;
    case 0x4cb7a4: fn_004cb7a4(c); return true;
    case 0x4cb7ac: fn_004cb7ac(c); return true;
    case 0x4cb7b6: fn_004cb7b6(c); return true;
    case 0x4cb7d1: fn_004cb7d1(c); return true;
    case 0x4cb7e9: fn_004cb7e9(c); return true;
    case 0x4cb7ed: fn_004cb7ed(c); return true;
    case 0x4cb7f2: fn_004cb7f2(c); return true;
    case 0x4cb828: fn_004cb828(c); return true;
    case 0x4cb830: fn_004cb830(c); return true;
    case 0x4cb83c: fn_004cb83c(c); return true;
    case 0x4cb84d: fn_004cb84d(c); return true;
    case 0x4cb860: fn_004cb860(c); return true;
    case 0x4cb874: fn_004cb874(c); return true;
    case 0x4cb87a: fn_004cb87a(c); return true;
    case 0x4cb885: fn_004cb885(c); return true;
    case 0x4cb898: fn_004cb898(c); return true;
    case 0x4cb8a9: fn_004cb8a9(c); return true;
    case 0x4cb8b7: fn_004cb8b7(c); return true;
    case 0x4cb8bb: fn_004cb8bb(c); return true;
    case 0x4cb8cf: fn_004cb8cf(c); return true;
    case 0x4cb8d5: fn_004cb8d5(c); return true;
    case 0x4cb8e0: fn_004cb8e0(c); return true;
    case 0x4cb8ea: fn_004cb8ea(c); return true;
    case 0x4cb8f1: fn_004cb8f1(c); return true;
    case 0x4cb8f6: fn_004cb8f6(c); return true;
    case 0x4cb900: fn_004cb900(c); return true;
    case 0x4cb90a: fn_004cb90a(c); return true;
    case 0x4cb914: fn_004cb914(c); return true;
    case 0x4cb920: fn_004cb920(c); return true;
    case 0x4cb927: fn_004cb927(c); return true;
    case 0x4cb931: fn_004cb931(c); return true;
    case 0x4cb938: fn_004cb938(c); return true;
    case 0x4cb941: fn_004cb941(c); return true;
    case 0x4cb945: fn_004cb945(c); return true;
    default: return false;
    }
}
