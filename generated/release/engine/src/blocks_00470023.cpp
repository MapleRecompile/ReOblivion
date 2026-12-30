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
__attribute__((noinline)) void fn_00870023(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00870023 FSTP ST0 */
    c->eip = 0x870025u; recomp_jump(c, 0x8704c4u); return;  /* 00870025 JMP 0x8704c4 */
}
__attribute__((noinline)) void fn_0087002a(X86 *RECOMP_CTX c) {
    {   /* 0087002a CALL 0x4f68c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x87002fu);
        recomp_call(c, 0x4f68c0u);
    }
    c->eip = 0x87002au; recomp_jump(c, 0x87002fu); return;
}
__attribute__((noinline)) void fn_0087002f(X86 *RECOMP_CTX c) {
    {   /* 0087002f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x870034u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x87002fu; recomp_jump(c, 0x870034u); return;
}
__attribute__((noinline)) void fn_00870034(X86 *RECOMP_CTX c) {
    {   /* 00870034 DEC EAX */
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
    {   /* 00870035 CMP EAX,0x6 */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x870038u; recomp_jump(c, 0x870051u); return; }  /* 00870038 JG 0x870051 */
    c->eip = 0x870038u; recomp_jump(c, 0x87003au); return;
}
__attribute__((noinline)) void fn_0087003a(X86 *RECOMP_CTX c) {
    {   /* 0087003a CALL 0x4f68c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x87003fu);
        recomp_call(c, 0x4f68c0u);
    }
    c->eip = 0x87003au; recomp_jump(c, 0x87003fu); return;
}
__attribute__((noinline)) void fn_0087003f(X86 *RECOMP_CTX c) {
    {   /* 0087003f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x870044u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x87003fu; recomp_jump(c, 0x870044u); return;
}
__attribute__((noinline)) void fn_00870044(X86 *RECOMP_CTX c) {
    {   /* 00870044 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00870045 MOV dword ptr [ESP + 0x1c],EAX */
    if (!c->eflags_sf) { c->eip = 0x870049u; recomp_jump(c, 0x870051u); return; }  /* 00870049 JNS 0x870051 */
    c->eip = 0x870049u; recomp_jump(c, 0x87004bu); return;
}
__attribute__((noinline)) void fn_0087004b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0087004b MOV dword ptr [ESP + 0x18],ESI */
    c->eip = 0x87004fu; recomp_jump(c, 0x87007au); return;  /* 0087004f JMP 0x87007a */
}
__attribute__((noinline)) void fn_00870051(X86 *RECOMP_CTX c) {
    {   /* 00870051 CALL 0x4f68c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x870056u);
        recomp_call(c, 0x4f68c0u);
    }
    c->eip = 0x870051u; recomp_jump(c, 0x870056u); return;
}
__attribute__((noinline)) void fn_00870056(X86 *RECOMP_CTX c) {
    {   /* 00870056 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x87005bu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x870056u; recomp_jump(c, 0x87005bu); return;
}
__attribute__((noinline)) void fn_0087005b(X86 *RECOMP_CTX c) {
    {   /* 0087005b DEC EAX */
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
    {   /* 0087005c CMP EAX,0x6 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x87005fu; recomp_jump(c, 0x87006bu); return; }  /* 0087005f JLE 0x87006b */
    c->eip = 0x87005fu; recomp_jump(c, 0x870061u); return;
}
__attribute__((noinline)) void fn_00870061(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x6u));  /* 00870061 MOV dword ptr [ESP + 0x18],0x6 */
    c->eip = 0x870069u; recomp_jump(c, 0x87007au); return;  /* 00870069 JMP 0x87007a */
}
__attribute__((noinline)) void fn_0087006b(X86 *RECOMP_CTX c) {
    {   /* 0087006b CALL 0x4f68c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x870070u);
        recomp_call(c, 0x4f68c0u);
    }
    c->eip = 0x87006bu; recomp_jump(c, 0x870070u); return;
}
__attribute__((noinline)) void fn_00870070(X86 *RECOMP_CTX c) {
    {   /* 00870070 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x870075u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x870070u; recomp_jump(c, 0x870075u); return;
}
__attribute__((noinline)) void fn_00870075(X86 *RECOMP_CTX c) {
    {   /* 00870075 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00870076 MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x870076u; recomp_jump(c, 0x87007au); return;
}
__attribute__((noinline)) void fn_0087007a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xdcu);  /* 0087007a LEA ECX,dword ptr [EBP + 0xdc] */
    {   /* 00870080 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00870081 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00870085 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x87008au);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x870085u; recomp_jump(c, 0x87008au); return;
}
__attribute__((noinline)) void fn_0087008a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0087008a MOV EBX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 0087008e MOV EDX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32(c->r[2]);  /* 00870091 MOV EAX,dword ptr [EDX] */
    {   /* 00870093 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00870094 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 00870098 CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x87009du);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x870098u; recomp_jump(c, 0x87009du); return;
}
__attribute__((noinline)) void fn_0087009d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 0087009d MOV ECX,dword ptr [EBP + 0x7c] */
    {   /* 008700a0 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8700a5u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x8700a0u; recomp_jump(c, 0x8700a5u); return;
}
__attribute__((noinline)) void fn_008700a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008700a5 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008700a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008700aa CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8700afu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8700aau; recomp_jump(c, 0x8700afu); return;
}
__attribute__((noinline)) void fn_008700af(X86 *RECOMP_CTX c) {
    wr32(0xad21a0u, (uint32_t)(0x0u));  /* 008700af MOV dword ptr [0xad21a0],0x0 */
    c->r[0] = rd32((c->r[5] + 0x7cu));  /* 008700b9 MOV EAX,dword ptr [EBP + 0x7c] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 008700bc MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 008700bf CMP ECX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x8700c1u; recomp_jump(c, 0x8700cau); return; }  /* 008700c1 JE 0x8700ca */
    c->eip = 0x8700c1u; recomp_jump(c, 0x8700c3u); return;
}
__attribute__((noinline)) void fn_008700c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 008700c3 MOV EAX,dword ptr [ECX] */
    {   /* 008700c5 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8700c8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8700c5u; recomp_jump(c, 0x8700c8u); return;
}
__attribute__((noinline)) void fn_008700c8(X86 *RECOMP_CTX c) {
    c->eip = 0x8700c8u; recomp_jump(c, 0x8700ccu); return;  /* 008700c8 JMP 0x8700cc */
}
__attribute__((noinline)) void fn_008700ca(X86 *RECOMP_CTX c) {
    {   /* 008700ca XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8700cau; recomp_jump(c, 0x8700ccu); return;
}
__attribute__((noinline)) void fn_008700cc(X86 *RECOMP_CTX c) {
    {   /* 008700cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 008700ce MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 008700d2 FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x8700d6u; recomp_jump(c, 0x8700deu); return; }  /* 008700d6 JGE 0x8700de */
    c->eip = 0x8700d6u; recomp_jump(c, 0x8700d8u); return;
}
__attribute__((noinline)) void fn_008700d8(X86 *RECOMP_CTX c) {
    {   /* 008700d8 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x8700d8u; recomp_jump(c, 0x8700deu); return;
}
__attribute__((noinline)) void fn_008700de(X86 *RECOMP_CTX c) {
    {   /* 008700de FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 008700e4 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[1] = 0x3cu;  /* 008700e8 MOV ECX,0x3c */
    c->r[7] = 0xb4f888u;  /* 008700ed MOV EDI,0xb4f888 */
    c->r[0] = 0xb4f8a0u;  /* 008700f2 MOV EAX,0xb4f8a0 */
    c->r[6] = imul2_32_f(c, c->r[6], 0xf0u);  /* 008700f7 IMUL ESI,ESI,0xf0 */
    {   /* 008700fd FSTP float ptr [0xad21a4] */
        wrf32(0xad21a4u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00870103 FLD float ptr [0x9eb4e0] */
    {   /* 00870109 ADD ESI,0xa58e68 */
        uint32_t a_ = c->r[6], b_ = 0xa58e68u;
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
    rep_movsd(c);  /* 0087010f MOVSD.REP */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00870111 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00870115 FDIV float ptr [ECX*0x4 + 0xa58e48] */
        double v_ = (double)rdf32((c->r[1] * 4u + 0xa58e48u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    c->r[4] = c->r[4];  /* 0087011c LEA ESP,dword ptr [ESP] */
    c->eip = 0x87011cu; recomp_jump(c, 0x870120u); return;
}
__attribute__((noinline)) void fn_00870120(X86 *RECOMP_CTX c) {
L_00870120: ;
    fpush_st(c, 0);  /* 00870120 FLD ST0 */
    {   /* 00870122 ADD EAX,0x50 */
        uint32_t a_ = c->r[0], b_ = 0x50u;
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
    {   /* 00870125 CMP EAX,0xb4f990 */
        uint32_t a_ = c->r[0], b_ = 0xb4f990u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0087012a FMUL float ptr [EAX + -0x60] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffa0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0087012d FSTP float ptr [EAX + -0x60] */
        wrf32((c->r[0] + 0xffffffa0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 00870130 FLD ST0 */
    {   /* 00870132 FMUL float ptr [EAX + -0x50] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffb0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00870135 FSTP float ptr [EAX + -0x50] */
        wrf32((c->r[0] + 0xffffffb0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 00870138 FLD ST0 */
    {   /* 0087013a FMUL float ptr [EAX + -0x40] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffc0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0087013d FSTP float ptr [EAX + -0x40] */
        wrf32((c->r[0] + 0xffffffc0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 00870140 FLD ST0 */
    {   /* 00870142 FMUL float ptr [EAX + -0x30] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffd0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00870145 FSTP float ptr [EAX + -0x30] */
        wrf32((c->r[0] + 0xffffffd0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 00870148 FLD ST0 */
    {   /* 0087014a FMUL float ptr [EAX + -0x20] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffe0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0087014d FSTP float ptr [EAX + -0x20] */
        wrf32((c->r[0] + 0xffffffe0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x00870120u); }  /* 00870150 JL 0x870120 */
    c->eip = 0x870150u; recomp_jump(c, 0x870152u); return;
}
__attribute__((noinline)) void fn_00870152(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00870152 FSTP ST0 */
    c->eip = 0x870154u; recomp_jump(c, 0x8704c4u); return;  /* 00870154 JMP 0x8704c4 */
}
__attribute__((noinline)) void fn_00870159(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0xe0u);  /* 00870159 LEA EDX,dword ptr [EBP + 0xe0] */
    {   /* 0087015f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00870160 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00870164 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x870169u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x870164u; recomp_jump(c, 0x870169u); return;
}
__attribute__((noinline)) void fn_00870169(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00870169 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 0087016d MOV EAX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32(c->r[0]);  /* 00870170 MOV EAX,dword ptr [EAX] */
    {   /* 00870172 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00870173 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 00870177 CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x87017cu);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x870177u; recomp_jump(c, 0x87017cu); return;
}
__attribute__((noinline)) void fn_0087017c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 0087017c MOV ECX,dword ptr [EBP + 0x7c] */
    {   /* 0087017f CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x870184u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x87017fu; recomp_jump(c, 0x870184u); return;
}
__attribute__((noinline)) void fn_00870184(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00870184 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00870188 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00870189 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x87018eu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x870189u; recomp_jump(c, 0x87018eu); return;
}
__attribute__((noinline)) void fn_0087018e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xd0u));  /* 0087018e MOV EAX,dword ptr [EBP + 0xd0] */
    {   /* 00870194 CMP EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x870197u; recomp_jump(c, 0x8701cau); return; }  /* 00870197 JE 0x8701ca */
    c->eip = 0x870197u; recomp_jump(c, 0x870199u); return;
}
__attribute__((noinline)) void fn_00870199(X86 *RECOMP_CTX c) {
    {   /* 00870199 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x87019cu; recomp_jump(c, 0x8701cau); return; }  /* 0087019c JE 0x8701ca */
    c->eip = 0x87019cu; recomp_jump(c, 0x87019eu); return;
}
__attribute__((noinline)) void fn_0087019e(X86 *RECOMP_CTX c) {
    {   /* 0087019e CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x8701a1u; recomp_jump(c, 0x870211u); return; }  /* 008701a1 JNE 0x870211 */
    c->eip = 0x8701a1u; recomp_jump(c, 0x8701a3u); return;
}
__attribute__((noinline)) void fn_008701a3(X86 *RECOMP_CTX c) {
    c->r[1] = 0x24u;  /* 008701a3 MOV ECX,0x24 */
    c->r[6] = 0xad22f0u;  /* 008701a8 MOV ESI,0xad22f0 */
    c->r[7] = 0xb4f888u;  /* 008701ad MOV EDI,0xb4f888 */
    rep_movsd(c);  /* 008701b2 MOVSD.REP */
    c->r[0] = rd32((c->r[5] + 0x94u));  /* 008701b4 MOV EAX,dword ptr [EBP + 0x94] */
    {   /* 008701ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008701bb MOV ECX,EBX */
    {   /* 008701bd CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8701c2u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8701bdu; recomp_jump(c, 0x8701c2u); return;
}
__attribute__((noinline)) void fn_008701c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xb4u));  /* 008701c2 MOV EAX,dword ptr [EBP + 0xb4] */
    c->eip = 0x8701c8u; recomp_jump(c, 0x870209u); return;  /* 008701c8 JMP 0x870209 */
}
__attribute__((noinline)) void fn_008701ca(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f366u)) & 0xffu);  /* 008701ca MOV AL,byte ptr [0xb4f366] */
    {   /* 008701cf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8701d1u; recomp_jump(c, 0x8701e4u); return; }  /* 008701d1 JNE 0x8701e4 */
    c->eip = 0x8701d1u; recomp_jump(c, 0x8701d3u); return;
}
__attribute__((noinline)) void fn_008701d3(X86 *RECOMP_CTX c) {
    c->r[1] = 0x40u;  /* 008701d3 MOV ECX,0x40 */
    c->r[6] = 0xad21f0u;  /* 008701d8 MOV ESI,0xad21f0 */
    c->r[7] = 0xb4f888u;  /* 008701dd MOV EDI,0xb4f888 */
    c->eip = 0x8701e2u; recomp_jump(c, 0x8701f3u); return;  /* 008701e2 JMP 0x8701f3 */
}
__attribute__((noinline)) void fn_008701e4(X86 *RECOMP_CTX c) {
    c->r[1] = 0x10u;  /* 008701e4 MOV ECX,0x10 */
    c->r[6] = 0xad21b0u;  /* 008701e9 MOV ESI,0xad21b0 */
    c->r[7] = 0xb4f888u;  /* 008701ee MOV EDI,0xb4f888 */
    c->eip = 0x8701eeu; recomp_jump(c, 0x8701f3u); return;
}
__attribute__((noinline)) void fn_008701f3(X86 *RECOMP_CTX c) {
    rep_movsd(c);  /* 008701f3 MOVSD.REP */
    c->r[0] = rd32((c->r[5] + 0x90u));  /* 008701f5 MOV EAX,dword ptr [EBP + 0x90] */
    {   /* 008701fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008701fc MOV ECX,EBX */
    {   /* 008701fe CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x870203u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8701feu; recomp_jump(c, 0x870203u); return;
}
__attribute__((noinline)) void fn_00870203(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xb0u));  /* 00870203 MOV EAX,dword ptr [EBP + 0xb0] */
    c->eip = 0x870203u; recomp_jump(c, 0x870209u); return;
}
__attribute__((noinline)) void fn_00870209(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00870209 MOV ECX,EBX */
    {   /* 0087020b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0087020c CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x870211u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x87020cu; recomp_jump(c, 0x870211u); return;
}
__attribute__((noinline)) void fn_00870211(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x7cu));  /* 00870211 MOV EAX,dword ptr [EBP + 0x7c] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00870214 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 00870217 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x870219u; recomp_jump(c, 0x870222u); return; }  /* 00870219 JE 0x870222 */
    c->eip = 0x870219u; recomp_jump(c, 0x87021bu); return;
}
__attribute__((noinline)) void fn_0087021b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0087021b MOV EDX,dword ptr [ECX] */
    {   /* 0087021d CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x870220u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x87021du; recomp_jump(c, 0x870220u); return;
}
__attribute__((noinline)) void fn_00870220(X86 *RECOMP_CTX c) {
    c->eip = 0x870220u; recomp_jump(c, 0x870224u); return;  /* 00870220 JMP 0x870224 */
}
__attribute__((noinline)) void fn_00870222(X86 *RECOMP_CTX c) {
    {   /* 00870222 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x870222u; recomp_jump(c, 0x870224u); return;
}
__attribute__((noinline)) void fn_00870224(X86 *RECOMP_CTX c) {
    {   /* 00870224 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00870226 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0087022a FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x87022eu; recomp_jump(c, 0x870236u); return; }  /* 0087022e JGE 0x870236 */
    c->eip = 0x87022eu; recomp_jump(c, 0x870230u); return;
}
__attribute__((noinline)) void fn_00870230(X86 *RECOMP_CTX c) {
    {   /* 00870230 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x870230u; recomp_jump(c, 0x870236u); return;
}
__attribute__((noinline)) void fn_00870236(X86 *RECOMP_CTX c) {
    {   /* 00870236 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 0087023c FSTP float ptr [0xad21a0] */
        wrf32(0xad21a0u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[5] + 0x7cu));  /* 00870242 MOV EAX,dword ptr [EBP + 0x7c] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00870245 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 00870248 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x87024au; recomp_jump(c, 0x870253u); return; }  /* 0087024a JE 0x870253 */
    c->eip = 0x87024au; recomp_jump(c, 0x87024cu); return;
}
__attribute__((noinline)) void fn_0087024c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0087024c MOV EAX,dword ptr [ECX] */
    {   /* 0087024e CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x870251u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x87024eu; recomp_jump(c, 0x870251u); return;
}
__attribute__((noinline)) void fn_00870251(X86 *RECOMP_CTX c) {
    c->eip = 0x870251u; recomp_jump(c, 0x870255u); return;  /* 00870251 JMP 0x870255 */
}
__attribute__((noinline)) void fn_00870253(X86 *RECOMP_CTX c) {
    {   /* 00870253 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x870253u; recomp_jump(c, 0x870255u); return;
}
__attribute__((noinline)) void fn_00870255(X86 *RECOMP_CTX c) {
    {   /* 00870255 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00870257 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0087025b FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x87025fu; recomp_jump(c, 0x870267u); return; }  /* 0087025f JGE 0x870267 */
    c->eip = 0x87025fu; recomp_jump(c, 0x870261u); return;
}
__attribute__((noinline)) void fn_00870261(X86 *RECOMP_CTX c) {
    {   /* 00870261 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x870261u; recomp_jump(c, 0x870267u); return;
}
__attribute__((noinline)) void fn_00870267(X86 *RECOMP_CTX c) {
    {   /* 00870267 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 0087026d FSTP float ptr [0xad21a4] */
        wrf32(0xad21a4u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x870273u; recomp_jump(c, 0x8704c4u); return;  /* 00870273 JMP 0x8704c4 */
}
__attribute__((noinline)) void fn_00870278(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xf0u);  /* 00870278 LEA ECX,dword ptr [EBP + 0xf0] */
    c->eip = 0x870278u; recomp_jump(c, 0x87027eu); return;
}
__attribute__((noinline)) void fn_0087027e(X86 *RECOMP_CTX c) {
    {   /* 0087027e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0087027f LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00870283 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x870288u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x870283u; recomp_jump(c, 0x870288u); return;
}
__attribute__((noinline)) void fn_00870288(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00870288 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 0087028c MOV EDX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32(c->r[2]);  /* 0087028f MOV EAX,dword ptr [EDX] */
    c->eip = 0x870291u; recomp_jump(c, 0x8704a8u); return;  /* 00870291 JMP 0x8704a8 */
}
__attribute__((noinline)) void fn_00870296(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xf4u);  /* 00870296 LEA EAX,dword ptr [EBP + 0xf4] */
    c->eip = 0x87029cu; recomp_jump(c, 0x870338u); return;  /* 0087029c JMP 0x870338 */
}
__attribute__((noinline)) void fn_008702a1(X86 *RECOMP_CTX c) {
    {   /* 008702a1 CALL 0x4f6920 */
        c->r[4] -= 4; wr32(c->r[4], 0x8702a6u);
        recomp_call(c, 0x4f6920u);
    }
    c->eip = 0x8702a1u; recomp_jump(c, 0x8702a6u); return;
}
__attribute__((noinline)) void fn_008702a6(X86 *RECOMP_CTX c) {
    {   /* 008702a6 FSTP float ptr [EBP + 0x108] */
        wrf32((c->r[5] + 0x108u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (c->r[5] + 0xf8u);  /* 008702ac LEA EDX,dword ptr [EBP + 0xf8] */
    {   /* 008702b2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 008702b3 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 008702b7 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x8702bcu);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x8702b7u; recomp_jump(c, 0x8702bcu); return;
}
__attribute__((noinline)) void fn_008702bc(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 008702bc MOV EBX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 008702c0 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32(c->r[0]);  /* 008702c3 MOV EAX,dword ptr [EAX] */
    {   /* 008702c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008702c6 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 008702ca CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8702cfu);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x8702cau; recomp_jump(c, 0x8702cfu); return;
}
__attribute__((noinline)) void fn_008702cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 008702cf MOV ECX,dword ptr [EBP + 0x7c] */
    {   /* 008702d2 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8702d7u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x8702d2u; recomp_jump(c, 0x8702d7u); return;
}
__attribute__((noinline)) void fn_008702d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008702d7 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008702db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008702dc CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8702e1u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8702dcu; recomp_jump(c, 0x8702e1u); return;
}
__attribute__((noinline)) void fn_008702e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 008702e1 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 008702e4 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 008702e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008702e8 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 008702ec CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8702f1u);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x8702ecu; recomp_jump(c, 0x8702f1u); return;
}
__attribute__((noinline)) void fn_008702f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x118u));  /* 008702f1 MOV EAX,dword ptr [EBP + 0x118] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008702f7 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008702fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008702fc CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x870301u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8702fcu; recomp_jump(c, 0x870301u); return;
}
__attribute__((noinline)) void fn_00870301(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 00870301 MOV EDX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 00870304 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 00870307 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00870308 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0087030c CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x870311u);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x87030cu; recomp_jump(c, 0x870311u); return;
}
__attribute__((noinline)) void fn_00870311(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x11cu));  /* 00870311 MOV EAX,dword ptr [EBP + 0x11c] */
    c->eip = 0x870317u; recomp_jump(c, 0x8704bau); return;  /* 00870317 JMP 0x8704ba */
}
__attribute__((noinline)) void fn_0087031c(X86 *RECOMP_CTX c) {
    {   /* 0087031c CALL 0x4f6880 */
        c->r[4] -= 4; wr32(c->r[4], 0x870321u);
        recomp_call(c, 0x4f6880u);
    }
    c->eip = 0x87031cu; recomp_jump(c, 0x870321u); return;
}
__attribute__((noinline)) void fn_00870321(X86 *RECOMP_CTX c) {
    {   /* 00870321 FSTP float ptr [EBP + 0x108] */
        wrf32((c->r[5] + 0x108u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00870327 CALL 0x4f68a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x87032cu);
        recomp_call(c, 0x4f68a0u);
    }
    c->eip = 0x870327u; recomp_jump(c, 0x87032cu); return;
}
__attribute__((noinline)) void fn_0087032c(X86 *RECOMP_CTX c) {
    {   /* 0087032c FSTP float ptr [EBP + 0x10c] */
        wrf32((c->r[5] + 0x10cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (c->r[5] + 0xfcu);  /* 00870332 LEA EAX,dword ptr [EBP + 0xfc] */
    c->eip = 0x870332u; recomp_jump(c, 0x870338u); return;
}
__attribute__((noinline)) void fn_00870338(X86 *RECOMP_CTX c) {
    {   /* 00870338 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00870339 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0087033d CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x870342u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x87033du; recomp_jump(c, 0x870342u); return;
}
__attribute__((noinline)) void fn_00870342(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00870342 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 00870346 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32(c->r[1]);  /* 00870349 MOV EAX,dword ptr [ECX] */
    c->eip = 0x87034bu; recomp_jump(c, 0x8704a8u); return;  /* 0087034b JMP 0x8704a8 */
}
__attribute__((noinline)) void fn_00870350(X86 *RECOMP_CTX c) {
    {   /* 00870350 CMP dword ptr [0xb4f1a4],ESI */
        uint32_t ad_ = 0xb4f1a4u;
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
    if (c->eflags_zf) { c->eip = 0x870356u; recomp_jump(c, 0x870365u); return; }  /* 00870356 JE 0x870365 */
    c->eip = 0x870356u; recomp_jump(c, 0x870358u); return;
}
__attribute__((noinline)) void fn_00870358(X86 *RECOMP_CTX c) {
    {   /* 00870358 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0087035a CALL dword ptr [0xb4f1a4] */
        uint32_t t_ = rd32(0xb4f1a4u);
        c->r[4] -= 4; wr32(c->r[4], 0x870360u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x87035au; recomp_jump(c, 0x870360u); return;
}
__attribute__((noinline)) void fn_00870360(X86 *RECOMP_CTX c) {
    {   /* 00870360 ADD ESP,0x4 */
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
    c->eip = 0x870363u; recomp_jump(c, 0x87036bu); return;  /* 00870363 JMP 0x87036b */
}
__attribute__((noinline)) void fn_00870365(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 00870365 FLD float ptr [0xa60f94] */
    c->eip = 0x870365u; recomp_jump(c, 0x87036bu); return;
}
__attribute__((noinline)) void fn_0087036b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa0ff28u));  /* 0087036b FLD float ptr [0xa0ff28] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00870371 FMUL ST1 */
    fpush(c, rdf64(0x9fb158u));  /* 00870373 FLD double ptr [0x9fb158] */
    {   /* 00870379 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0087037b FNSTSW AX */
    fdrop(c);  /* 0087037d FSTP ST0 */
    {   /* 0087037f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x870382u; recomp_jump(c, 0x8703beu); return; }  /* 00870382 JE 0x8703be */
    c->eip = 0x870382u; recomp_jump(c, 0x870384u); return;
}
__attribute__((noinline)) void fn_00870384(X86 *RECOMP_CTX c) {
    {   /* 00870384 CMP dword ptr [0xb4f1a4],ESI */
        uint32_t ad_ = 0xb4f1a4u;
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
    if (c->eflags_zf) { c->eip = 0x87038au; recomp_jump(c, 0x870399u); return; }  /* 0087038a JE 0x870399 */
    c->eip = 0x87038au; recomp_jump(c, 0x87038cu); return;
}
__attribute__((noinline)) void fn_0087038c(X86 *RECOMP_CTX c) {
    {   /* 0087038c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0087038e CALL dword ptr [0xb4f1a4] */
        uint32_t t_ = rd32(0xb4f1a4u);
        c->r[4] -= 4; wr32(c->r[4], 0x870394u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x87038eu; recomp_jump(c, 0x870394u); return;
}
__attribute__((noinline)) void fn_00870394(X86 *RECOMP_CTX c) {
    {   /* 00870394 ADD ESP,0x4 */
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
    c->eip = 0x870397u; recomp_jump(c, 0x87039fu); return;  /* 00870397 JMP 0x87039f */
}
__attribute__((noinline)) void fn_00870399(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 00870399 FLD float ptr [0xa60f94] */
    c->eip = 0x870399u; recomp_jump(c, 0x87039fu); return;
}
__attribute__((noinline)) void fn_0087039f(X86 *RECOMP_CTX c) {
    {   /* 0087039f FMUL float ptr [0xa0ff28] */
        double v_ = (double)rdf32(0xa0ff28u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, rdf64(0x9ebfb8u));  /* 008703a5 FLD double ptr [0x9ebfb8] */
    {   /* 008703ab FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008703ad FNSTSW AX */
    fdrop(c);  /* 008703af FSTP ST0 */
    {   /* 008703b1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8703b4u; recomp_jump(c, 0x8703beu); return; }  /* 008703b4 JP 0x8703be */
    c->eip = 0x8703b4u; recomp_jump(c, 0x8703b6u); return;
}
__attribute__((noinline)) void fn_008703b6(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 008703b6 FLD double ptr [0x9ebfb8] */
    c->eip = 0x8703bcu; recomp_jump(c, 0x87041bu); return;  /* 008703bc JMP 0x87041b */
}
__attribute__((noinline)) void fn_008703be(X86 *RECOMP_CTX c) {
    {   /* 008703be CMP dword ptr [0xb4f1a4],ESI */
        uint32_t ad_ = 0xb4f1a4u;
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
    if (c->eflags_zf) { c->eip = 0x8703c4u; recomp_jump(c, 0x8703d3u); return; }  /* 008703c4 JE 0x8703d3 */
    c->eip = 0x8703c4u; recomp_jump(c, 0x8703c6u); return;
}
__attribute__((noinline)) void fn_008703c6(X86 *RECOMP_CTX c) {
    {   /* 008703c6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008703c8 CALL dword ptr [0xb4f1a4] */
        uint32_t t_ = rd32(0xb4f1a4u);
        c->r[4] -= 4; wr32(c->r[4], 0x8703ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8703c8u; recomp_jump(c, 0x8703ceu); return;
}
__attribute__((noinline)) void fn_008703ce(X86 *RECOMP_CTX c) {
    {   /* 008703ce ADD ESP,0x4 */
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
    c->eip = 0x8703d1u; recomp_jump(c, 0x8703d9u); return;  /* 008703d1 JMP 0x8703d9 */
}
__attribute__((noinline)) void fn_008703d3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008703d3 FLD float ptr [0xa60f94] */
    c->eip = 0x8703d3u; recomp_jump(c, 0x8703d9u); return;
}
__attribute__((noinline)) void fn_008703d9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa0ff28u));  /* 008703d9 FLD float ptr [0xa0ff28] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 008703df FMUL ST1 */
    fpush(c, rdf64(0x9fb158u));  /* 008703e1 FLD double ptr [0x9fb158] */
    {   /* 008703e7 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008703e9 FNSTSW AX */
    fdrop(c);  /* 008703eb FSTP ST0 */
    {   /* 008703ed TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8703f0u; recomp_jump(c, 0x8703fau); return; }  /* 008703f0 JNE 0x8703fa */
    c->eip = 0x8703f0u; recomp_jump(c, 0x8703f2u); return;
}
__attribute__((noinline)) void fn_008703f2(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 008703f2 FLD double ptr [0x9fb158] */
    c->eip = 0x8703f8u; recomp_jump(c, 0x87041bu); return;  /* 008703f8 JMP 0x87041b */
}
__attribute__((noinline)) void fn_008703fa(X86 *RECOMP_CTX c) {
    {   /* 008703fa CMP dword ptr [0xb4f1a4],ESI */
        uint32_t ad_ = 0xb4f1a4u;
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
    if (c->eflags_zf) { c->eip = 0x870400u; recomp_jump(c, 0x87040fu); return; }  /* 00870400 JE 0x87040f */
    c->eip = 0x870400u; recomp_jump(c, 0x870402u); return;
}
__attribute__((noinline)) void fn_00870402(X86 *RECOMP_CTX c) {
    {   /* 00870402 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00870404 CALL dword ptr [0xb4f1a4] */
        uint32_t t_ = rd32(0xb4f1a4u);
        c->r[4] -= 4; wr32(c->r[4], 0x87040au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x870404u; recomp_jump(c, 0x87040au); return;
}
__attribute__((noinline)) void fn_0087040a(X86 *RECOMP_CTX c) {
    {   /* 0087040a ADD ESP,0x4 */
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
    c->eip = 0x87040du; recomp_jump(c, 0x870415u); return;  /* 0087040d JMP 0x870415 */
}
__attribute__((noinline)) void fn_0087040f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0087040f FLD float ptr [0xa60f94] */
    c->eip = 0x87040fu; recomp_jump(c, 0x870415u); return;
}
__attribute__((noinline)) void fn_00870415(X86 *RECOMP_CTX c) {
    {   /* 00870415 FMUL float ptr [0xa0ff28] */
        double v_ = (double)rdf32(0xa0ff28u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->eip = 0x870415u; recomp_jump(c, 0x87041bu); return;
}
__attribute__((noinline)) void fn_0087041b(X86 *RECOMP_CTX c) {
    {   /* 0087041b FSTP float ptr [EBP + 0x88] */
        wrf32((c->r[5] + 0x88u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00870421 CALL 0x4f68e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x870426u);
        recomp_call(c, 0x4f68e0u);
    }
    c->eip = 0x870421u; recomp_jump(c, 0x870426u); return;
}
__attribute__((noinline)) void fn_00870426(X86 *RECOMP_CTX c) {
    {   /* 00870426 FSTP float ptr [EBP + 0x110] */
        wrf32((c->r[5] + 0x110u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0087042c CALL 0x4f6900 */
        c->r[4] -= 4; wr32(c->r[4], 0x870431u);
        recomp_call(c, 0x4f6900u);
    }
    c->eip = 0x87042cu; recomp_jump(c, 0x870431u); return;
}
__attribute__((noinline)) void fn_00870431(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x100u);  /* 00870431 LEA EDX,dword ptr [EBP + 0x100] */
    {   /* 00870437 FSTP float ptr [EBP + 0x114] */
        wrf32((c->r[5] + 0x114u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0087043d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0087043e LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00870442 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x870447u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x870442u; recomp_jump(c, 0x870447u); return;
}
__attribute__((noinline)) void fn_00870447(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00870447 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 0087044b MOV EAX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32(c->r[0]);  /* 0087044e MOV EAX,dword ptr [EAX] */
    {   /* 00870450 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00870451 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 00870455 CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x87045au);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x870455u; recomp_jump(c, 0x87045au); return;
}
__attribute__((noinline)) void fn_0087045a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 0087045a MOV ECX,dword ptr [EBP + 0x7c] */
    {   /* 0087045d CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x870462u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x87045du; recomp_jump(c, 0x870462u); return;
}
__attribute__((noinline)) void fn_00870462(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00870462 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00870466 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00870467 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x87046cu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x870467u; recomp_jump(c, 0x87046cu); return;
}
__attribute__((noinline)) void fn_0087046c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 0087046c MOV ECX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0087046f MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 00870472 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00870473 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 00870477 CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x87047cu);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x870477u; recomp_jump(c, 0x87047cu); return;
}
__attribute__((noinline)) void fn_0087047c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x118u));  /* 0087047c MOV EAX,dword ptr [EBP + 0x118] */
    c->eip = 0x870482u; recomp_jump(c, 0x8704bau); return;  /* 00870482 JMP 0x8704ba */
}
__attribute__((noinline)) void fn_00870484(X86 *RECOMP_CTX c) {
    {   /* 00870484 CALL 0x4f6900 */
        c->r[4] -= 4; wr32(c->r[4], 0x870489u);
        recomp_call(c, 0x4f6900u);
    }
    c->eip = 0x870484u; recomp_jump(c, 0x870489u); return;
}
__attribute__((noinline)) void fn_00870489(X86 *RECOMP_CTX c) {
    {   /* 00870489 FSTP float ptr [EBP + 0x108] */
        wrf32((c->r[5] + 0x108u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (c->r[5] + 0x104u);  /* 0087048f LEA EDX,dword ptr [EBP + 0x104] */
    {   /* 00870495 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00870496 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0087049a CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x87049fu);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x87049au; recomp_jump(c, 0x87049fu); return;
}
__attribute__((noinline)) void fn_0087049f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0087049f MOV EBX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 008704a3 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32(c->r[0]);  /* 008704a6 MOV EAX,dword ptr [EAX] */
    c->eip = 0x8704a6u; recomp_jump(c, 0x8704a8u); return;
}
__attribute__((noinline)) void fn_008704a8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 008704a8 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 008704ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008704ad CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8704b2u);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x8704adu; recomp_jump(c, 0x8704b2u); return;
}
__attribute__((noinline)) void fn_008704b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 008704b2 MOV ECX,dword ptr [EBP + 0x7c] */
    {   /* 008704b5 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8704bau);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x8704b5u; recomp_jump(c, 0x8704bau); return;
}
__attribute__((noinline)) void fn_008704ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008704ba MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008704be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008704bf CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8704c4u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8704bfu; recomp_jump(c, 0x8704c4u); return;
}
__attribute__((noinline)) void fn_008704c4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x38u));  /* 008704c4 MOV EDX,dword ptr [EBP + 0x38] */
    c->r[1] = (c->r[4] + 0x14u);  /* 008704c7 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 008704cb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008704cc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x40u);  /* 008704cd LEA ECX,dword ptr [EBP + 0x40] */
    {   /* 008704d0 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8704d5u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8704d0u; recomp_jump(c, 0x8704d5u); return;
}
__attribute__((noinline)) void fn_008704d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x38u));  /* 008704d5 MOV EAX,dword ptr [EBP + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008704d8 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008704dc INC EAX */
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
    wr32((c->r[5] + 0x38u), (uint32_t)(c->r[0]));  /* 008704dd MOV dword ptr [EBP + 0x38],EAX */
    {   /* 008704e0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008704e2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x8704e2u; recomp_jump(c, 0x8704e3u); return;
}
__attribute__((noinline)) void fn_008704e3(X86 *RECOMP_CTX c) {
    {   /* 008704e3 CMP ECX,ESI */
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
    wr8((c->r[4] + 0x24u), (uint8_t)(0x0u));  /* 008704e5 MOV byte ptr [ESP + 0x24],0x0 */
    if (c->eflags_zf) { c->eip = 0x8704eau; recomp_jump(c, 0x8704f6u); return; }  /* 008704ea JE 0x8704f6 */
    c->eip = 0x8704eau; recomp_jump(c, 0x8704ecu); return;
}
__attribute__((noinline)) void fn_008704ec(X86 *RECOMP_CTX c) {
    {   /* 008704ec DEC dword ptr [ECX + 0x5c] */
        uint32_t ad_ = (c->r[1] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8704efu; recomp_jump(c, 0x8704f6u); return; }  /* 008704ef JNE 0x8704f6 */
    c->eip = 0x8704efu; recomp_jump(c, 0x8704f1u); return;
}
__attribute__((noinline)) void fn_008704f1(X86 *RECOMP_CTX c) {
    {   /* 008704f1 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8704f6u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8704f1u; recomp_jump(c, 0x8704f6u); return;
}
__attribute__((noinline)) void fn_008704f6(X86 *RECOMP_CTX c) {
    {   /* 008704f6 CMP EBX,ESI */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 008704f8 MOV dword ptr [ESP + 0x24],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x870500u; recomp_jump(c, 0x87050eu); return; }  /* 00870500 JE 0x87050e */
    c->eip = 0x870500u; recomp_jump(c, 0x870502u); return;
}
__attribute__((noinline)) void fn_00870502(X86 *RECOMP_CTX c) {
    {   /* 00870502 DEC dword ptr [EBX + 0x60] */
        uint32_t ad_ = (c->r[3] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x870505u; recomp_jump(c, 0x87050eu); return; }  /* 00870505 JNE 0x87050e */
    c->eip = 0x870505u; recomp_jump(c, 0x870507u); return;
}
__attribute__((noinline)) void fn_00870507(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00870507 MOV ECX,EBX */
    {   /* 00870509 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x87050eu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x870509u; recomp_jump(c, 0x87050eu); return;
}
__attribute__((noinline)) void fn_0087050e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0087050e MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00870512 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00870513 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00870514 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00870516 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00870517 MOV dword ptr FS:[0x0],ECX */
    {   /* 0087051e ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 00870521 RET 0x1c */
}
bool unit_00870023(X86* c, uint32_t va) {
    switch (va) {
    case 0x870023: fn_00870023(c); return true;
    case 0x87002a: fn_0087002a(c); return true;
    case 0x87002f: fn_0087002f(c); return true;
    case 0x870034: fn_00870034(c); return true;
    case 0x87003a: fn_0087003a(c); return true;
    case 0x87003f: fn_0087003f(c); return true;
    case 0x870044: fn_00870044(c); return true;
    case 0x87004b: fn_0087004b(c); return true;
    case 0x870051: fn_00870051(c); return true;
    case 0x870056: fn_00870056(c); return true;
    case 0x87005b: fn_0087005b(c); return true;
    case 0x870061: fn_00870061(c); return true;
    case 0x87006b: fn_0087006b(c); return true;
    case 0x870070: fn_00870070(c); return true;
    case 0x870075: fn_00870075(c); return true;
    case 0x87007a: fn_0087007a(c); return true;
    case 0x87008a: fn_0087008a(c); return true;
    case 0x87009d: fn_0087009d(c); return true;
    case 0x8700a5: fn_008700a5(c); return true;
    case 0x8700af: fn_008700af(c); return true;
    case 0x8700c3: fn_008700c3(c); return true;
    case 0x8700c8: fn_008700c8(c); return true;
    case 0x8700ca: fn_008700ca(c); return true;
    case 0x8700cc: fn_008700cc(c); return true;
    case 0x8700d8: fn_008700d8(c); return true;
    case 0x8700de: fn_008700de(c); return true;
    case 0x870120: fn_00870120(c); return true;
    case 0x870152: fn_00870152(c); return true;
    case 0x870159: fn_00870159(c); return true;
    case 0x870169: fn_00870169(c); return true;
    case 0x87017c: fn_0087017c(c); return true;
    case 0x870184: fn_00870184(c); return true;
    case 0x87018e: fn_0087018e(c); return true;
    case 0x870199: fn_00870199(c); return true;
    case 0x87019e: fn_0087019e(c); return true;
    case 0x8701a3: fn_008701a3(c); return true;
    case 0x8701c2: fn_008701c2(c); return true;
    case 0x8701ca: fn_008701ca(c); return true;
    case 0x8701d3: fn_008701d3(c); return true;
    case 0x8701e4: fn_008701e4(c); return true;
    case 0x8701f3: fn_008701f3(c); return true;
    case 0x870203: fn_00870203(c); return true;
    case 0x870209: fn_00870209(c); return true;
    case 0x870211: fn_00870211(c); return true;
    case 0x87021b: fn_0087021b(c); return true;
    case 0x870220: fn_00870220(c); return true;
    case 0x870222: fn_00870222(c); return true;
    case 0x870224: fn_00870224(c); return true;
    case 0x870230: fn_00870230(c); return true;
    case 0x870236: fn_00870236(c); return true;
    case 0x87024c: fn_0087024c(c); return true;
    case 0x870251: fn_00870251(c); return true;
    case 0x870253: fn_00870253(c); return true;
    case 0x870255: fn_00870255(c); return true;
    case 0x870261: fn_00870261(c); return true;
    case 0x870267: fn_00870267(c); return true;
    case 0x870278: fn_00870278(c); return true;
    case 0x87027e: fn_0087027e(c); return true;
    case 0x870288: fn_00870288(c); return true;
    case 0x870296: fn_00870296(c); return true;
    case 0x8702a1: fn_008702a1(c); return true;
    case 0x8702a6: fn_008702a6(c); return true;
    case 0x8702bc: fn_008702bc(c); return true;
    case 0x8702cf: fn_008702cf(c); return true;
    case 0x8702d7: fn_008702d7(c); return true;
    case 0x8702e1: fn_008702e1(c); return true;
    case 0x8702f1: fn_008702f1(c); return true;
    case 0x870301: fn_00870301(c); return true;
    case 0x870311: fn_00870311(c); return true;
    case 0x87031c: fn_0087031c(c); return true;
    case 0x870321: fn_00870321(c); return true;
    case 0x87032c: fn_0087032c(c); return true;
    case 0x870338: fn_00870338(c); return true;
    case 0x870342: fn_00870342(c); return true;
    case 0x870350: fn_00870350(c); return true;
    case 0x870358: fn_00870358(c); return true;
    case 0x870360: fn_00870360(c); return true;
    case 0x870365: fn_00870365(c); return true;
    case 0x87036b: fn_0087036b(c); return true;
    case 0x870384: fn_00870384(c); return true;
    case 0x87038c: fn_0087038c(c); return true;
    case 0x870394: fn_00870394(c); return true;
    case 0x870399: fn_00870399(c); return true;
    case 0x87039f: fn_0087039f(c); return true;
    case 0x8703b6: fn_008703b6(c); return true;
    case 0x8703be: fn_008703be(c); return true;
    case 0x8703c6: fn_008703c6(c); return true;
    case 0x8703ce: fn_008703ce(c); return true;
    case 0x8703d3: fn_008703d3(c); return true;
    case 0x8703d9: fn_008703d9(c); return true;
    case 0x8703f2: fn_008703f2(c); return true;
    case 0x8703fa: fn_008703fa(c); return true;
    case 0x870402: fn_00870402(c); return true;
    case 0x87040a: fn_0087040a(c); return true;
    case 0x87040f: fn_0087040f(c); return true;
    case 0x870415: fn_00870415(c); return true;
    case 0x87041b: fn_0087041b(c); return true;
    case 0x870426: fn_00870426(c); return true;
    case 0x870431: fn_00870431(c); return true;
    case 0x870447: fn_00870447(c); return true;
    case 0x87045a: fn_0087045a(c); return true;
    case 0x870462: fn_00870462(c); return true;
    case 0x87046c: fn_0087046c(c); return true;
    case 0x87047c: fn_0087047c(c); return true;
    case 0x870484: fn_00870484(c); return true;
    case 0x870489: fn_00870489(c); return true;
    case 0x87049f: fn_0087049f(c); return true;
    case 0x8704a8: fn_008704a8(c); return true;
    case 0x8704b2: fn_008704b2(c); return true;
    case 0x8704ba: fn_008704ba(c); return true;
    case 0x8704c4: fn_008704c4(c); return true;
    case 0x8704d5: fn_008704d5(c); return true;
    case 0x8704e3: fn_008704e3(c); return true;
    case 0x8704ec: fn_008704ec(c); return true;
    case 0x8704f1: fn_008704f1(c); return true;
    case 0x8704f6: fn_008704f6(c); return true;
    case 0x870502: fn_00870502(c); return true;
    case 0x870507: fn_00870507(c); return true;
    case 0x87050e: fn_0087050e(c); return true;
    default: return false;
    }
}
