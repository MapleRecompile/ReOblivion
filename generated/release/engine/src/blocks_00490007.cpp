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
__attribute__((noinline)) void fn_00890007(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00890007 MOV EDI,EAX */
    {   /* 00890009 CMP dword ptr [0xad2054],EBP */
        uint32_t ad_ = 0xad2054u;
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
    wr32(0xad2540u, (uint32_t)(0x3f800000u));  /* 0089000f MOV dword ptr [0xad2540],0x3f800000 */
    wr32(0xad2544u, (uint32_t)(0x3f800000u));  /* 00890019 MOV dword ptr [0xad2544],0x3f800000 */
    wr32(0xad2548u, (uint32_t)(0x0u));  /* 00890023 MOV dword ptr [0xad2548],0x0 */
    wr32(0xad254cu, (uint32_t)(0x0u));  /* 0089002d MOV dword ptr [0xad254c],0x0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 00890037 MOV dword ptr [ESP + 0x24],EBP */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x89003bu; recomp_jump(c, 0x89015cu); return; }  /* 0089003b JBE 0x89015c */
    c->eip = 0x89003bu; recomp_jump(c, 0x890041u); return;
}
__attribute__((noinline)) void fn_00890041(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad2058u));  /* 00890041 FLD float ptr [0xad2058] */
    c->r[1] = c->r[7];  /* 00890047 MOV ECX,EDI */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 00890049 FADD ST0,ST0 */
    wr32(0xad2560u, (uint32_t)(0x0u));  /* 0089004b MOV dword ptr [0xad2560],0x0 */
    {   /* 00890055 FSTP float ptr [0xad2564] */
        wrf32(0xad2564u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0089005b CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x890060u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x89005bu; recomp_jump(c, 0x890060u); return;
}
__attribute__((noinline)) void fn_00890060(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 00890060 MOV EBP,dword ptr [ESP + 0x28] */
    {   /* 00890064 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890065 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890066 CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x89006bu);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x890066u; recomp_jump(c, 0x89006bu); return;
}
__attribute__((noinline)) void fn_0089006b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0089006b MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0089006f ADD ESP,0x8 */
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
    {   /* 00890072 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00890073 MOV ECX,ESI */
    {   /* 00890075 CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x89007au);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x890075u; recomp_jump(c, 0x89007au); return;
}
__attribute__((noinline)) void fn_0089007a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xbcu), (uint32_t)(c->r[3]));  /* 0089007a MOV dword ptr [ESI + 0xbc],EBX */
    wr32((c->r[6] + 0x90u), (uint32_t)(0x2u));  /* 00890080 MOV dword ptr [ESI + 0x90],0x2 */
    c->r[1] = rd32(0xae8000u);  /* 0089008a MOV ECX,dword ptr [0xae8000] */
    {   /* 00890090 CMP dword ptr [ECX + 0x200],EBX */
        uint32_t ad_ = (c->r[1] + 0x200u);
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
    if (c->eflags_zf) { c->eip = 0x890096u; recomp_jump(c, 0x8900a0u); return; }  /* 00890096 JE 0x8900a0 */
    c->eip = 0x890096u; recomp_jump(c, 0x890098u); return;
}
__attribute__((noinline)) void fn_00890098(X86 *RECOMP_CTX c) {
    {   /* 00890098 CMP dword ptr [ECX + 0x204],EBX */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x89009eu; recomp_jump(c, 0x8900b9u); return; }  /* 0089009e JNE 0x8900b9 */
    c->eip = 0x89009eu; recomp_jump(c, 0x8900a0u); return;
}
__attribute__((noinline)) void fn_008900a0(X86 *RECOMP_CTX c) {
    {   /* 008900a0 CMP byte ptr [ECX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20cu);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8900a7u; recomp_jump(c, 0x8900b9u); return; }  /* 008900a7 JNE 0x8900b9 */
    c->eip = 0x8900a7u; recomp_jump(c, 0x8900a9u); return;
}
__attribute__((noinline)) void fn_008900a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 008900a9 MOV EAX,dword ptr [ECX] */
    {   /* 008900ab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008900ad CALL dword ptr [EAX + 0x144] */
        uint32_t t_ = rd32((c->r[0] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x8900b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8900adu; recomp_jump(c, 0x8900b3u); return;
}
__attribute__((noinline)) void fn_008900b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 008900b3 MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x8900b3u; recomp_jump(c, 0x8900b9u); return;
}
__attribute__((noinline)) void fn_008900b9(X86 *RECOMP_CTX c) {
    {   /* 008900b9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 008900ba MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 008900be CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8900c3u);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x8900beu; recomp_jump(c, 0x8900c3u); return;
}
__attribute__((noinline)) void fn_008900c3(X86 *RECOMP_CTX c) {
    {   /* 008900c3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008900c4 MOV ECX,ESI */
    {   /* 008900c6 CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x8900cbu);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x8900c6u; recomp_jump(c, 0x8900cbu); return;
}
__attribute__((noinline)) void fn_008900cb(X86 *RECOMP_CTX c) {
    {   /* 008900cb CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x8900d0u);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x8900cbu; recomp_jump(c, 0x8900d0u); return;
}
__attribute__((noinline)) void fn_008900d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008900d0 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008900d4 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8900d9u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x8900d4u; recomp_jump(c, 0x8900d9u); return;
}
__attribute__((noinline)) void fn_008900d9(X86 *RECOMP_CTX c) {
    {   /* 008900d9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008900da PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008900db CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x8900e0u);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x8900dbu; recomp_jump(c, 0x8900e0u); return;
}
__attribute__((noinline)) void fn_008900e0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad2058u));  /* 008900e0 FLD float ptr [0xad2058] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 008900e6 FADD ST0,ST0 */
    wr32(0xad2564u, (uint32_t)(0x0u));  /* 008900e8 MOV dword ptr [0xad2564],0x0 */
    {   /* 008900f2 ADD ESP,0x8 */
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
    {   /* 008900f5 FSTP float ptr [0xad2560] */
        wrf32(0xad2560u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0xbcu), (uint32_t)(0x2u));  /* 008900fb MOV dword ptr [ESI + 0xbc],0x2 */
    c->r[1] = rd32(0xae8000u);  /* 00890105 MOV ECX,dword ptr [0xae8000] */
    {   /* 0089010b CMP dword ptr [ECX + 0x200],EBX */
        uint32_t ad_ = (c->r[1] + 0x200u);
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
    if (c->eflags_zf) { c->eip = 0x890111u; recomp_jump(c, 0x89011bu); return; }  /* 00890111 JE 0x89011b */
    c->eip = 0x890111u; recomp_jump(c, 0x890113u); return;
}
__attribute__((noinline)) void fn_00890113(X86 *RECOMP_CTX c) {
    {   /* 00890113 CMP dword ptr [ECX + 0x204],EBX */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x890119u; recomp_jump(c, 0x890134u); return; }  /* 00890119 JNE 0x890134 */
    c->eip = 0x890119u; recomp_jump(c, 0x89011bu); return;
}
__attribute__((noinline)) void fn_0089011b(X86 *RECOMP_CTX c) {
    {   /* 0089011b CMP byte ptr [ECX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20cu);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x890122u; recomp_jump(c, 0x890134u); return; }  /* 00890122 JNE 0x890134 */
    c->eip = 0x890122u; recomp_jump(c, 0x890124u); return;
}
__attribute__((noinline)) void fn_00890124(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00890124 MOV EDX,dword ptr [ECX] */
    {   /* 00890126 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890128 CALL dword ptr [EDX + 0x144] */
        uint32_t t_ = rd32((c->r[2] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x89012eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x890128u; recomp_jump(c, 0x89012eu); return;
}
__attribute__((noinline)) void fn_0089012e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0089012e MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x89012eu; recomp_jump(c, 0x890134u); return;
}
__attribute__((noinline)) void fn_00890134(X86 *RECOMP_CTX c) {
    {   /* 00890134 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 00890135 MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 00890139 CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89013eu);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x890139u; recomp_jump(c, 0x89013eu); return;
}
__attribute__((noinline)) void fn_0089013e(X86 *RECOMP_CTX c) {
    {   /* 0089013e CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x890143u);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x89013eu; recomp_jump(c, 0x890143u); return;
}
__attribute__((noinline)) void fn_00890143(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00890143 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32(0xad2054u);  /* 00890147 MOV ECX,dword ptr [0xad2054] */
    {   /* 0089014d INC EAX */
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
    {   /* 0089014e CMP EAX,ECX */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00890150 MOV dword ptr [ESP + 0x24],EAX */
    if (c->eflags_cf) { c->eip = 0x890154u; recomp_jump(c, 0x890041u); return; }  /* 00890154 JB 0x890041 */
    c->eip = 0x890154u; recomp_jump(c, 0x89015au); return;
}
__attribute__((noinline)) void fn_0089015a(X86 *RECOMP_CTX c) {
    {   /* 0089015a XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x89015au; recomp_jump(c, 0x89015cu); return;
}
__attribute__((noinline)) void fn_0089015c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f248u);  /* 0089015c MOV ECX,dword ptr [0xb4f248] */
    {   /* 00890162 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890163 CALL 0x86cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x890168u);
        recomp_call(c, 0x86cc30u);
    }
    c->eip = 0x890163u; recomp_jump(c, 0x890168u); return;
}
__attribute__((noinline)) void fn_00890168(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00890168 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0089016c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089016d MOV ECX,ESI */
    wr32((c->r[6] + 0xbcu), (uint32_t)(c->r[5]));  /* 0089016f MOV dword ptr [ESI + 0xbc],EBP */
    wr32((c->r[6] + 0x90u), (uint32_t)(0x3u));  /* 00890175 MOV dword ptr [ESI + 0x90],0x3 */
    {   /* 0089017f CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x890184u);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x89017fu; recomp_jump(c, 0x890184u); return;
}
__attribute__((noinline)) void fn_00890184(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 00890184 MOV ECX,dword ptr [ESI + 0x70] */
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 00890187 MOV EDX,dword ptr [ECX + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0089018a MOV EAX,dword ptr [ESP + 0x4c] */
    c->r[1] = rd32(c->r[0]);  /* 0089018e MOV ECX,dword ptr [EAX] */
    c->r[3] = rd32((c->r[2] + 0x4u));  /* 00890190 MOV EBX,dword ptr [EDX + 0x4] */
    {   /* 00890193 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x890198u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x890193u; recomp_jump(c, 0x890198u); return;
}
__attribute__((noinline)) void fn_00890198(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 00890198 MOV EDI,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 0089019b MOV EBP,EAX */
    {   /* 0089019d CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x89019fu; recomp_jump(c, 0x8901d0u); return; }  /* 0089019f JE 0x8901d0 */
    c->eip = 0x89019fu; recomp_jump(c, 0x8901a1u); return;
}
__attribute__((noinline)) void fn_008901a1(X86 *RECOMP_CTX c) {
    {   /* 008901a1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8901a3u; recomp_jump(c, 0x8901bfu); return; }  /* 008901a3 JE 0x8901bf */
    c->eip = 0x8901a3u; recomp_jump(c, 0x8901a5u); return;
}
__attribute__((noinline)) void fn_008901a5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008901a5 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008901a8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008901a9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8901afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8901a9u; recomp_jump(c, 0x8901afu); return;
}
__attribute__((noinline)) void fn_008901af(X86 *RECOMP_CTX c) {
    {   /* 008901af TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8901b1u; recomp_jump(c, 0x8901bfu); return; }  /* 008901b1 JNE 0x8901bf */
    c->eip = 0x8901b1u; recomp_jump(c, 0x8901b3u); return;
}
__attribute__((noinline)) void fn_008901b3(X86 *RECOMP_CTX c) {
    {   /* 008901b3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8901b5u; recomp_jump(c, 0x8901bfu); return; }  /* 008901b5 JE 0x8901bf */
    c->eip = 0x8901b5u; recomp_jump(c, 0x8901b7u); return;
}
__attribute__((noinline)) void fn_008901b7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008901b7 MOV EDX,dword ptr [EDI] */
    {   /* 008901b9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008901bb MOV ECX,EDI */
    {   /* 008901bd CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8901bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8901bdu; recomp_jump(c, 0x8901bfu); return;
}
__attribute__((noinline)) void fn_008901bf(X86 *RECOMP_CTX c) {
    {   /* 008901bf TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 008901c1 MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8901c4u; recomp_jump(c, 0x8901d0u); return; }  /* 008901c4 JE 0x8901d0 */
    c->eip = 0x8901c4u; recomp_jump(c, 0x8901c6u); return;
}
__attribute__((noinline)) void fn_008901c6(X86 *RECOMP_CTX c) {
    {   /* 008901c6 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 008901c9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008901ca CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8901d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8901cau; recomp_jump(c, 0x8901d0u); return;
}
__attribute__((noinline)) void fn_008901d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 008901d0 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008901d4 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 008901d8 MOV EDX,dword ptr [ESP + 0x14] */
    wr32(0xad2548u, (uint32_t)(c->r[0]));  /* 008901dc MOV dword ptr [0xad2548],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008901e1 MOV EAX,dword ptr [ESP + 0x18] */
    wr32(0xad2554u, (uint32_t)(c->r[0]));  /* 008901e5 MOV dword ptr [0xad2554],EAX */
    c->r[0] = rd32(0xad2050u);  /* 008901ea MOV EAX,dword ptr [0xad2050] */
    {   /* 008901ef SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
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
    wr32(0xad254cu, (uint32_t)(c->r[1]));  /* 008901f2 MOV dword ptr [0xad254c],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008901f8 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32(0xad2550u, (uint32_t)(c->r[2]));  /* 008901fc MOV dword ptr [0xad2550],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00890202 MOV EDX,dword ptr [ESP + 0x20] */
    wr32(0xad2540u, (uint32_t)(0x3f800000u));  /* 00890206 MOV dword ptr [0xad2540],0x3f800000 */
    wr32(0xad2544u, (uint32_t)(0x3f800000u));  /* 00890210 MOV dword ptr [0xad2544],0x3f800000 */
    wr32(0xad2558u, (uint32_t)(c->r[1]));  /* 0089021a MOV dword ptr [0xad2558],ECX */
    wr32(0xad255cu, (uint32_t)(c->r[2]));  /* 00890220 MOV dword ptr [0xad255c],EDX */
    if (c->eflags_zf) { c->eip = 0x890226u; recomp_jump(c, 0x890241u); return; }  /* 00890226 JE 0x890241 */
    c->eip = 0x890226u; recomp_jump(c, 0x890228u); return;
}
__attribute__((noinline)) void fn_00890228(X86 *RECOMP_CTX c) {
    {   /* 00890228 DEC EAX */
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
    wr32(0xad2530u, (uint32_t)(0x3f800000u));  /* 00890229 MOV dword ptr [0xad2530],0x3f800000 */
    if (!c->eflags_zf) { c->eip = 0x890233u; recomp_jump(c, 0x89024bu); return; }  /* 00890233 JNE 0x89024b */
    c->eip = 0x890233u; recomp_jump(c, 0x890235u); return;
}
__attribute__((noinline)) void fn_00890235(X86 *RECOMP_CTX c) {
    wr32(0xad2534u, (uint32_t)(0x0u));  /* 00890235 MOV dword ptr [0xad2534],0x0 */
    c->eip = 0x89023fu; recomp_jump(c, 0x890255u); return;  /* 0089023f JMP 0x890255 */
}
__attribute__((noinline)) void fn_00890241(X86 *RECOMP_CTX c) {
    wr32(0xad2530u, (uint32_t)(0x0u));  /* 00890241 MOV dword ptr [0xad2530],0x0 */
    c->eip = 0x890241u; recomp_jump(c, 0x89024bu); return;
}
__attribute__((noinline)) void fn_0089024b(X86 *RECOMP_CTX c) {
    wr32(0xad2534u, (uint32_t)(0x3f800000u));  /* 0089024b MOV dword ptr [0xad2534],0x3f800000 */
    c->eip = 0x89024bu; recomp_jump(c, 0x890255u); return;
}
__attribute__((noinline)) void fn_00890255(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x50u));  /* 00890255 MOV EDI,dword ptr [ESP + 0x50] */
    c->r[1] = rd32(c->r[7]);  /* 00890259 MOV ECX,dword ptr [EDI] */
    {   /* 0089025b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89025du; recomp_jump(c, 0x890271u); return; }  /* 0089025d JNE 0x890271 */
    c->eip = 0x89025du; recomp_jump(c, 0x89025fu); return;
}
__attribute__((noinline)) void fn_0089025f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f800000u));  /* 0089025f MOV dword ptr [ESP + 0x38],0x3f800000 */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f800000u));  /* 00890267 MOV dword ptr [ESP + 0x3c],0x3f800000 */
    c->eip = 0x89026fu; recomp_jump(c, 0x890281u); return;  /* 0089026f JMP 0x890281 */
}
__attribute__((noinline)) void fn_00890271(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00890271 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00890275 MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 00890279 MOV dword ptr [ESP + 0x38],EAX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 0089027d MOV dword ptr [ESP + 0x3c],EDX */
    c->eip = 0x89027du; recomp_jump(c, 0x890281u); return;
}
__attribute__((noinline)) void fn_00890281(X86 *RECOMP_CTX c) {
    {   /* 00890281 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x890283u; recomp_jump(c, 0x890294u); return; }  /* 00890283 JE 0x890294 */
    c->eip = 0x890283u; recomp_jump(c, 0x890285u); return;
}
__attribute__((noinline)) void fn_00890285(X86 *RECOMP_CTX c) {
    {   /* 00890285 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x89028au);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x890285u; recomp_jump(c, 0x89028au); return;
}
__attribute__((noinline)) void fn_0089028a(X86 *RECOMP_CTX c) {
    {   /* 0089028a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089028b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089028d CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x890292u);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x89028du; recomp_jump(c, 0x890292u); return;
}
__attribute__((noinline)) void fn_00890292(X86 *RECOMP_CTX c) {
    c->eip = 0x890292u; recomp_jump(c, 0x89029du); return;  /* 00890292 JMP 0x89029d */
}
__attribute__((noinline)) void fn_00890294(X86 *RECOMP_CTX c) {
    {   /* 00890294 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890296 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890298 CALL 0x87b130 */
        c->r[4] -= 4; wr32(c->r[4], 0x89029du);
        recomp_call(c, 0x87b130u);
    }
    c->eip = 0x890298u; recomp_jump(c, 0x89029du); return;
}
__attribute__((noinline)) void fn_0089029d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0089029d MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x200u));  /* 008902a3 MOV EAX,dword ptr [ECX + 0x200] */
    c->r[3] = 0x1u;  /* 008902a9 MOV EBX,0x1 */
    {   /* 008902ae ADD ESP,0x8 */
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
    {   /* 008902b1 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8902b3u; recomp_jump(c, 0x8902bdu); return; }  /* 008902b3 JE 0x8902bd */
    c->eip = 0x8902b3u; recomp_jump(c, 0x8902b5u); return;
}
__attribute__((noinline)) void fn_008902b5(X86 *RECOMP_CTX c) {
    {   /* 008902b5 CMP dword ptr [ECX + 0x204],EBX */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x8902bbu; recomp_jump(c, 0x8902d9u); return; }  /* 008902bb JNE 0x8902d9 */
    c->eip = 0x8902bbu; recomp_jump(c, 0x8902bdu); return;
}
__attribute__((noinline)) void fn_008902bd(X86 *RECOMP_CTX c) {
    {   /* 008902bd CMP byte ptr [ECX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20cu);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8902c4u; recomp_jump(c, 0x8902d9u); return; }  /* 008902c4 JNE 0x8902d9 */
    c->eip = 0x8902c4u; recomp_jump(c, 0x8902c6u); return;
}
__attribute__((noinline)) void fn_008902c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 008902c6 MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[4] + 0x34u);  /* 008902c8 LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 008902cc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008902cd CALL dword ptr [EAX + 0x144] */
        uint32_t t_ = rd32((c->r[0] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x8902d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8902cdu; recomp_jump(c, 0x8902d3u); return;
}
__attribute__((noinline)) void fn_008902d3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 008902d3 MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x8902d3u; recomp_jump(c, 0x8902d9u); return;
}
__attribute__((noinline)) void fn_008902d9(X86 *RECOMP_CTX c) {
    {   /* 008902d9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 008902da MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 008902de CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8902e3u);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x8902deu; recomp_jump(c, 0x8902e3u); return;
}
__attribute__((noinline)) void fn_008902e3(X86 *RECOMP_CTX c) {
    {   /* 008902e3 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x8902e6u; recomp_jump(c, 0x8902edu); return; }  /* 008902e6 JE 0x8902ed */
    c->eip = 0x8902e6u; recomp_jump(c, 0x8902e8u); return;
}
__attribute__((noinline)) void fn_008902e8(X86 *RECOMP_CTX c) {
    {   /* 008902e8 CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x8902edu);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x8902e8u; recomp_jump(c, 0x8902edu); return;
}
__attribute__((noinline)) void fn_008902ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 008902ed MOV EAX,dword ptr [ESI + 0x70] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 008902f0 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 008902f3 MOV ESI,dword ptr [ECX + 0x4] */
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 008902f6 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 008902f9 ADD ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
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
    {   /* 008902fc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8902feu; recomp_jump(c, 0x89031fu); return; }  /* 008902fe JE 0x89031f */
    c->eip = 0x8902feu; recomp_jump(c, 0x890300u); return;
}
__attribute__((noinline)) void fn_00890300(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00890300 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00890303 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890304 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x89030au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x890304u; recomp_jump(c, 0x89030au); return;
}
__attribute__((noinline)) void fn_0089030a(X86 *RECOMP_CTX c) {
    {   /* 0089030a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89030cu; recomp_jump(c, 0x890319u); return; }  /* 0089030c JNE 0x890319 */
    c->eip = 0x89030cu; recomp_jump(c, 0x89030eu); return;
}
__attribute__((noinline)) void fn_0089030e(X86 *RECOMP_CTX c) {
    {   /* 0089030e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x890310u; recomp_jump(c, 0x890319u); return; }  /* 00890310 JE 0x890319 */
    c->eip = 0x890310u; recomp_jump(c, 0x890312u); return;
}
__attribute__((noinline)) void fn_00890312(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00890312 MOV EAX,dword ptr [EDI] */
    {   /* 00890314 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00890315 MOV ECX,EDI */
    {   /* 00890317 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x890319u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x890317u; recomp_jump(c, 0x890319u); return;
}
__attribute__((noinline)) void fn_00890319(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 00890319 MOV dword ptr [ESI],0x0 */
    c->eip = 0x890319u; recomp_jump(c, 0x89031fu); return;
}
__attribute__((noinline)) void fn_0089031f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0089031f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00890323 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb4f248u);  /* 00890324 MOV ECX,dword ptr [0xb4f248] */
    {   /* 0089032a CALL 0x86cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x89032fu);
        recomp_call(c, 0x86cc30u);
    }
    c->eip = 0x89032au; recomp_jump(c, 0x89032fu); return;
}
__attribute__((noinline)) void fn_0089032f(X86 *RECOMP_CTX c) {
    {   /* 0089032f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00890330 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00890331 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00890332 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00890333 ADD ESP,0x34 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00890336 RET 0x10 */
}
__attribute__((noinline)) void fn_00890340(X86 *RECOMP_CTX c) {
    {   /* 00890340 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00890341 MOV EBP,ESP */
    {   /* 00890343 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00890346 SUB ESP,0x52c */
        uint32_t a_ = c->r[4], b_ = 0x52cu;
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
    c->r[0] = rd32(0xad3404u);  /* 0089034c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00890351 MOV dword ptr [ESP + 0x10],ECX */
    {   /* 00890355 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = 0xa58764u;  /* 00890356 MOV EDX,0xa58764 */
    {   /* 0089035b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089035c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089035e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1a0u), (uint32_t)(c->r[2]));  /* 0089035f MOV dword ptr [ESP + 0x1a0],EDX */
    wr32((c->r[4] + 0x1a4u), (uint32_t)(c->r[6]));  /* 00890366 MOV dword ptr [ESP + 0x1a4],ESI */
    wr32((c->r[4] + 0x1a8u), (uint32_t)(c->r[6]));  /* 0089036d MOV dword ptr [ESP + 0x1a8],ESI */
    wr32((c->r[4] + 0x1acu), (uint32_t)(c->r[6]));  /* 00890374 MOV dword ptr [ESP + 0x1ac],ESI */
    wr32((c->r[4] + 0x534u), (uint32_t)(c->r[0]));  /* 0089037b MOV dword ptr [ESP + 0x534],EAX */
    {   /* 00890382 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0xfu;  /* 00890384 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x1b0u);  /* 00890389 LEA EDI,dword ptr [ESP + 0x1b0] */
    rep_stosd(c);  /* 00890390 STOSD.REP */
    wr32((c->r[4] + 0x1ecu), (uint32_t)(c->r[2]));  /* 00890392 MOV dword ptr [ESP + 0x1ec],EDX */
    wr32((c->r[4] + 0x1f0u), (uint32_t)(c->r[6]));  /* 00890399 MOV dword ptr [ESP + 0x1f0],ESI */
    wr32((c->r[4] + 0x1f4u), (uint32_t)(c->r[6]));  /* 008903a0 MOV dword ptr [ESP + 0x1f4],ESI */
    wr32((c->r[4] + 0x1f8u), (uint32_t)(c->r[6]));  /* 008903a7 MOV dword ptr [ESP + 0x1f8],ESI */
    c->r[1] = 0xfu;  /* 008903ae MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x1fcu);  /* 008903b3 LEA EDI,dword ptr [ESP + 0x1fc] */
    rep_stosd(c);  /* 008903ba STOSD.REP */
    wr32((c->r[4] + 0x238u), (uint32_t)(c->r[2]));  /* 008903bc MOV dword ptr [ESP + 0x238],EDX */
    wr32((c->r[4] + 0x23cu), (uint32_t)(c->r[6]));  /* 008903c3 MOV dword ptr [ESP + 0x23c],ESI */
    wr32((c->r[4] + 0x240u), (uint32_t)(c->r[6]));  /* 008903ca MOV dword ptr [ESP + 0x240],ESI */
    wr32((c->r[4] + 0x244u), (uint32_t)(c->r[6]));  /* 008903d1 MOV dword ptr [ESP + 0x244],ESI */
    c->r[1] = 0xfu;  /* 008903d8 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x248u);  /* 008903dd LEA EDI,dword ptr [ESP + 0x248] */
    rep_stosd(c);  /* 008903e4 STOSD.REP */
    c->r[3] = 0x9eb416u;  /* 008903e6 MOV EBX,0x9eb416 */
    wr32((c->r[4] + 0x284u), (uint32_t)(c->r[2]));  /* 008903eb MOV dword ptr [ESP + 0x284],EDX */
    wr32((c->r[4] + 0x288u), (uint32_t)(0xa5891cu));  /* 008903f2 MOV dword ptr [ESP + 0x288],0xa5891c */
    wr32((c->r[4] + 0x28cu), (uint32_t)(c->r[3]));  /* 008903fd MOV dword ptr [ESP + 0x28c],EBX */
    wr32((c->r[4] + 0x290u), (uint32_t)(c->r[6]));  /* 00890404 MOV dword ptr [ESP + 0x290],ESI */
    wr32((c->r[4] + 0x294u), (uint32_t)(c->r[6]));  /* 0089040b MOV dword ptr [ESP + 0x294],ESI */
    c->r[1] = 0xeu;  /* 00890412 MOV ECX,0xe */
    c->r[7] = (c->r[4] + 0x298u);  /* 00890417 LEA EDI,dword ptr [ESP + 0x298] */
    rep_stosd(c);  /* 0089041e STOSD.REP */
    wr32((c->r[4] + 0x2d0u), (uint32_t)(c->r[2]));  /* 00890420 MOV dword ptr [ESP + 0x2d0],EDX */
    c->r[1] = 0xfu;  /* 00890427 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x2e0u);  /* 0089042c LEA EDI,dword ptr [ESP + 0x2e0] */
    c->r[2] = 0xa58900u;  /* 00890433 MOV EDX,0xa58900 */
    wr32((c->r[4] + 0x2d4u), (uint32_t)(c->r[6]));  /* 00890438 MOV dword ptr [ESP + 0x2d4],ESI */
    wr32((c->r[4] + 0x2d8u), (uint32_t)(c->r[6]));  /* 0089043f MOV dword ptr [ESP + 0x2d8],ESI */
    wr32((c->r[4] + 0x2dcu), (uint32_t)(c->r[6]));  /* 00890446 MOV dword ptr [ESP + 0x2dc],ESI */
    rep_stosd(c);  /* 0089044d STOSD.REP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0089044f MOV dword ptr [ESP + 0x20],EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(0xa588f4u));  /* 00890453 MOV dword ptr [ESP + 0x24],0xa588f4 */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0089045b MOV dword ptr [ESP + 0x28],EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 0089045f MOV dword ptr [ESP + 0x2c],ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 00890463 MOV dword ptr [ESP + 0x30],ESI */
    c->r[1] = 0xeu;  /* 00890467 MOV ECX,0xe */
    c->r[7] = (c->r[4] + 0x34u);  /* 0089046c LEA EDI,dword ptr [ESP + 0x34] */
    rep_stosd(c);  /* 00890470 STOSD.REP */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[2]));  /* 00890472 MOV dword ptr [ESP + 0x6c],EDX */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[6]));  /* 00890476 MOV dword ptr [ESP + 0x70],ESI */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[6]));  /* 0089047a MOV dword ptr [ESP + 0x74],ESI */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[6]));  /* 0089047e MOV dword ptr [ESP + 0x78],ESI */
    c->r[1] = 0xfu;  /* 00890482 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x7cu);  /* 00890487 LEA EDI,dword ptr [ESP + 0x7c] */
    rep_stosd(c);  /* 0089048b STOSD.REP */
    wr32((c->r[4] + 0xb8u), (uint32_t)(0xa5b474u));  /* 0089048d MOV dword ptr [ESP + 0xb8],0xa5b474 */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[6]));  /* 00890498 MOV dword ptr [ESP + 0xbc],ESI */
    wr32((c->r[4] + 0xc0u), (uint32_t)(c->r[6]));  /* 0089049f MOV dword ptr [ESP + 0xc0],ESI */
    wr32((c->r[4] + 0xc4u), (uint32_t)(c->r[6]));  /* 008904a6 MOV dword ptr [ESP + 0xc4],ESI */
    c->r[1] = 0xfu;  /* 008904ad MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0xc8u);  /* 008904b2 LEA EDI,dword ptr [ESP + 0xc8] */
    rep_stosd(c);  /* 008904b9 STOSD.REP */
    c->r[1] = 0xfu;  /* 008904bb MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x114u);  /* 008904c0 LEA EDI,dword ptr [ESP + 0x114] */
    wr32((c->r[4] + 0x104u), (uint32_t)(0xa5b450u));  /* 008904c7 MOV dword ptr [ESP + 0x104],0xa5b450 */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[6]));  /* 008904d2 MOV dword ptr [ESP + 0x108],ESI */
    wr32((c->r[4] + 0x10cu), (uint32_t)(c->r[6]));  /* 008904d9 MOV dword ptr [ESP + 0x10c],ESI */
    wr32((c->r[4] + 0x110u), (uint32_t)(c->r[6]));  /* 008904e0 MOV dword ptr [ESP + 0x110],ESI */
    rep_stosd(c);  /* 008904e7 STOSD.REP */
    wr32((c->r[4] + 0x150u), (uint32_t)(c->r[2]));  /* 008904e9 MOV dword ptr [ESP + 0x150],EDX */
    wr32((c->r[4] + 0x154u), (uint32_t)(0xa5b444u));  /* 008904f0 MOV dword ptr [ESP + 0x154],0xa5b444 */
    wr32((c->r[4] + 0x158u), (uint32_t)(c->r[3]));  /* 008904fb MOV dword ptr [ESP + 0x158],EBX */
    wr32((c->r[4] + 0x15cu), (uint32_t)(c->r[6]));  /* 00890502 MOV dword ptr [ESP + 0x15c],ESI */
    wr32((c->r[4] + 0x160u), (uint32_t)(c->r[6]));  /* 00890509 MOV dword ptr [ESP + 0x160],ESI */
    c->r[1] = 0xeu;  /* 00890510 MOV ECX,0xe */
    c->r[7] = (c->r[4] + 0x164u);  /* 00890515 LEA EDI,dword ptr [ESP + 0x164] */
    rep_stosd(c);  /* 0089051c STOSD.REP */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0089051e MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00890522 ADD EAX,0xa8 */
        uint32_t a_ = c->r[0], b_ = 0xa8u;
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00890527 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0089052b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0089052d MOV dword ptr [ESP + 0x14],ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00890531 MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x890531u; recomp_jump(c, 0x890535u); return;
}
__attribute__((noinline)) void fn_00890535(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + c->r[0] + 0x1a0u);  /* 00890535 LEA EDI,dword ptr [ESP + EAX*0x1 + 0x1a0] */
    c->r[0] = rd32(c->r[7]);  /* 0089053c MOV EAX,dword ptr [EDI] */
    {   /* 0089053e CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x890540u; recomp_jump(c, 0x8905d2u); return; }  /* 00890540 JE 0x8905d2 */
    c->eip = 0x890540u; recomp_jump(c, 0x890546u); return;
}
__attribute__((noinline)) void fn_00890546(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x320u);  /* 00890546 LEA ECX,dword ptr [ESP + 0x320] */
    {   /* 0089054d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089054e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089054f CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x890554u);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x89054fu; recomp_jump(c, 0x890554u); return;
}
__attribute__((noinline)) void fn_00890554(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00890554 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00890558 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x434u);  /* 00890559 LEA EAX,dword ptr [ESP + 0x434] */
    {   /* 00890560 PUSH 0xa5b434 */
        uint32_t v_ = 0xa5b434u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890565 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890566 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x89056bu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x890566u; recomp_jump(c, 0x89056bu); return;
}
__attribute__((noinline)) void fn_0089056b(X86 *RECOMP_CTX c) {
    {   /* 0089056b ADD ESP,0x14 */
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
    {   /* 0089056e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089056f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x430u);  /* 00890570 LEA ECX,dword ptr [ESP + 0x430] */
    {   /* 00890577 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00890578 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0089057c PUSH 0xa55de0 */
        uint32_t v_ = 0xa55de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890581 ADD EDI,0x4 */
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
    {   /* 00890584 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x334u);  /* 00890585 LEA EDX,dword ptr [ESP + 0x334] */
    {   /* 0089058c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089058d CALL 0x8b09f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x890592u);
        recomp_call(c, 0x8b09f0u);
    }
    c->eip = 0x89058du; recomp_jump(c, 0x890592u); return;
}
__attribute__((noinline)) void fn_00890592(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00890592 MOV EBX,EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00890594 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[7] = rd32((c->r[0] + 0xffffffecu));  /* 00890598 MOV EDI,dword ptr [EAX + -0x14] */
    {   /* 0089059b CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x89059du; recomp_jump(c, 0x8905d2u); return; }  /* 0089059d JE 0x8905d2 */
    c->eip = 0x89059du; recomp_jump(c, 0x89059fu); return;
}
__attribute__((noinline)) void fn_0089059f(X86 *RECOMP_CTX c) {
    {   /* 0089059f CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x8905a1u; recomp_jump(c, 0x8905bdu); return; }  /* 008905a1 JE 0x8905bd */
    c->eip = 0x8905a1u; recomp_jump(c, 0x8905a3u); return;
}
__attribute__((noinline)) void fn_008905a3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008905a3 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008905a6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008905a7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8905adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8905a7u; recomp_jump(c, 0x8905adu); return;
}
__attribute__((noinline)) void fn_008905ad(X86 *RECOMP_CTX c) {
    {   /* 008905ad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8905afu; recomp_jump(c, 0x8905bdu); return; }  /* 008905af JNE 0x8905bd */
    c->eip = 0x8905afu; recomp_jump(c, 0x8905b1u); return;
}
__attribute__((noinline)) void fn_008905b1(X86 *RECOMP_CTX c) {
    {   /* 008905b1 CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x8905b3u; recomp_jump(c, 0x8905bdu); return; }  /* 008905b3 JE 0x8905bd */
    c->eip = 0x8905b3u; recomp_jump(c, 0x8905b5u); return;
}
__attribute__((noinline)) void fn_008905b5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008905b5 MOV EDX,dword ptr [EDI] */
    {   /* 008905b7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008905b9 MOV ECX,EDI */
    {   /* 008905bb CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8905bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8905bbu; recomp_jump(c, 0x8905bdu); return;
}
__attribute__((noinline)) void fn_008905bd(X86 *RECOMP_CTX c) {
    {   /* 008905bd CMP EBX,ESI */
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
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008905bf MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[0] + 0xffffffecu), (uint32_t)(c->r[3]));  /* 008905c3 MOV dword ptr [EAX + -0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x8905c6u; recomp_jump(c, 0x8905d2u); return; }  /* 008905c6 JE 0x8905d2 */
    c->eip = 0x8905c6u; recomp_jump(c, 0x8905c8u); return;
}
__attribute__((noinline)) void fn_008905c8(X86 *RECOMP_CTX c) {
    {   /* 008905c8 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008905cb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008905cc CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8905d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8905ccu; recomp_jump(c, 0x8905d2u); return;
}
__attribute__((noinline)) void fn_008905d2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 008905d2 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[4] + c->r[7] + 0x20u));  /* 008905d6 MOV EAX,dword ptr [ESP + EDI*0x1 + 0x20] */
    {   /* 008905da CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x8905dcu; recomp_jump(c, 0x89066du); return; }  /* 008905dc JE 0x89066d */
    c->eip = 0x8905dcu; recomp_jump(c, 0x8905e2u); return;
}
__attribute__((noinline)) void fn_008905e2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x320u);  /* 008905e2 LEA ECX,dword ptr [ESP + 0x320] */
    {   /* 008905e9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008905ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008905eb CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x8905f0u);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x8905ebu; recomp_jump(c, 0x8905f0u); return;
}
__attribute__((noinline)) void fn_008905f0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008905f0 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008905f4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x434u);  /* 008905f5 LEA EAX,dword ptr [ESP + 0x434] */
    {   /* 008905fc PUSH 0xa5b424 */
        uint32_t v_ = 0xa5b424u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890601 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890602 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x890607u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x890602u; recomp_jump(c, 0x890607u); return;
}
__attribute__((noinline)) void fn_00890607(X86 *RECOMP_CTX c) {
    {   /* 00890607 ADD ESP,0x14 */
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
    {   /* 0089060a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089060b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x430u);  /* 0089060c LEA ECX,dword ptr [ESP + 0x430] */
    {   /* 00890613 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00890614 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 00890618 PUSH 0xa55dc0 */
        uint32_t v_ = 0xa55dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + c->r[7] + 0x34u);  /* 0089061d LEA EDX,dword ptr [ESP + EDI*0x1 + 0x34] */
    {   /* 00890621 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x334u);  /* 00890622 LEA EAX,dword ptr [ESP + 0x334] */
    {   /* 00890629 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089062a CALL 0x8b1180 */
        c->r[4] -= 4; wr32(c->r[4], 0x89062fu);
        recomp_call(c, 0x8b1180u);
    }
    c->eip = 0x89062au; recomp_jump(c, 0x89062fu); return;
}
__attribute__((noinline)) void fn_0089062f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0089062f MOV ECX,dword ptr [ESP + 0x10] */
    c->r[7] = rd32(c->r[1]);  /* 00890633 MOV EDI,dword ptr [ECX] */
    c->r[3] = c->r[0];  /* 00890635 MOV EBX,EAX */
    {   /* 00890637 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x890639u; recomp_jump(c, 0x89066du); return; }  /* 00890639 JE 0x89066d */
    c->eip = 0x890639u; recomp_jump(c, 0x89063bu); return;
}
__attribute__((noinline)) void fn_0089063b(X86 *RECOMP_CTX c) {
    {   /* 0089063b CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x89063du; recomp_jump(c, 0x890659u); return; }  /* 0089063d JE 0x890659 */
    c->eip = 0x89063du; recomp_jump(c, 0x89063fu); return;
}
__attribute__((noinline)) void fn_0089063f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0089063f LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00890642 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890643 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x890649u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x890643u; recomp_jump(c, 0x890649u); return;
}
__attribute__((noinline)) void fn_00890649(X86 *RECOMP_CTX c) {
    {   /* 00890649 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89064bu; recomp_jump(c, 0x890659u); return; }  /* 0089064b JNE 0x890659 */
    c->eip = 0x89064bu; recomp_jump(c, 0x89064du); return;
}
__attribute__((noinline)) void fn_0089064d(X86 *RECOMP_CTX c) {
    {   /* 0089064d CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x89064fu; recomp_jump(c, 0x890659u); return; }  /* 0089064f JE 0x890659 */
    c->eip = 0x89064fu; recomp_jump(c, 0x890651u); return;
}
__attribute__((noinline)) void fn_00890651(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00890651 MOV EAX,dword ptr [EDI] */
    {   /* 00890653 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00890655 MOV ECX,EDI */
    {   /* 00890657 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x890659u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x890657u; recomp_jump(c, 0x890659u); return;
}
__attribute__((noinline)) void fn_00890659(X86 *RECOMP_CTX c) {
    {   /* 00890659 CMP EBX,ESI */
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
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0089065b MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 0089065f MOV dword ptr [ECX],EBX */
    if (c->eflags_zf) { c->eip = 0x890661u; recomp_jump(c, 0x89066du); return; }  /* 00890661 JE 0x89066d */
    c->eip = 0x890661u; recomp_jump(c, 0x890663u); return;
}
__attribute__((noinline)) void fn_00890663(X86 *RECOMP_CTX c) {
    {   /* 00890663 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 00890666 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890667 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x89066du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x890667u; recomp_jump(c, 0x89066du); return;
}
__attribute__((noinline)) void fn_0089066d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0089066d MOV EAX,dword ptr [ESP + 0x18] */
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00890671 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00890675 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00890679 ADD EAX,0x4c */
        uint32_t a_ = c->r[0], b_ = 0x4cu;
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
    {   /* 0089067c INC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089067d ADD EDI,0x4 */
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
    {   /* 00890680 CMP EAX,0x17c */
        uint32_t a_ = c->r[0], b_ = 0x17cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 00890685 MOV dword ptr [ESP + 0x14],EBX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 00890689 MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0089068d MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x890691u; recomp_jump(c, 0x890535u); return; }  /* 00890691 JL 0x890535 */
    c->eip = 0x890691u; recomp_jump(c, 0x890697u); return;
}
__attribute__((noinline)) void fn_00890697(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x534u));  /* 00890697 MOV ECX,dword ptr [ESP + 0x534] */
    {   /* 0089069e CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x8906a3u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x89069eu; recomp_jump(c, 0x8906a3u); return;
}
__attribute__((noinline)) void fn_008906a3(X86 *RECOMP_CTX c) {
    {   /* 008906a3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008906a4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008906a5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 008906a6 MOV ESP,EBP */
    {   /* 008906a8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008906a9 RET */
}
__attribute__((noinline)) void fn_008906b0(X86 *RECOMP_CTX c) {
    {   /* 008906b0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008906b2 PUSH 0x990038 */
        uint32_t v_ = 0x990038u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008906b7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008906bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008906be MOV dword ptr FS:[0x0],ESP */
    {   /* 008906c5 SUB ESP,0xc */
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
    {   /* 008906c8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 008906c9 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 008906cd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008906ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008906cf MOV ESI,ECX */
    {   /* 008906d1 CALL 0x6c4f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8906d6u);
        recomp_call(c, 0x6c4f50u);
    }
    c->eip = 0x8906d1u; recomp_jump(c, 0x8906d6u); return;
}
__attribute__((noinline)) void fn_008906d6(X86 *RECOMP_CTX c) {
    {   /* 008906d6 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008906d9 MOV EDI,EAX */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008906db MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 008906de CMP ECX,dword ptr [EDI] */
        uint32_t a_ = c->r[1], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008906e0 MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x8906e8u; recomp_jump(c, 0x890704u); return; }  /* 008906e8 JE 0x890704 */
    c->eip = 0x8906e8u; recomp_jump(c, 0x8906eau); return;
}
__attribute__((noinline)) void fn_008906ea(X86 *RECOMP_CTX c) {
    {   /* 008906ea TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8906ecu; recomp_jump(c, 0x8906f8u); return; }  /* 008906ec JE 0x8906f8 */
    c->eip = 0x8906ecu; recomp_jump(c, 0x8906eeu); return;
}
__attribute__((noinline)) void fn_008906ee(X86 *RECOMP_CTX c) {
    {   /* 008906ee DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8906f1u; recomp_jump(c, 0x8906f8u); return; }  /* 008906f1 JNE 0x8906f8 */
    c->eip = 0x8906f1u; recomp_jump(c, 0x8906f3u); return;
}
__attribute__((noinline)) void fn_008906f3(X86 *RECOMP_CTX c) {
    {   /* 008906f3 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8906f8u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8906f3u; recomp_jump(c, 0x8906f8u); return;
}
__attribute__((noinline)) void fn_008906f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008906f8 MOV EAX,dword ptr [EDI] */
    {   /* 008906fa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[0]));  /* 008906fc MOV dword ptr [ESI + 0x70],EAX */
    if (c->eflags_zf) { c->eip = 0x8906ffu; recomp_jump(c, 0x890704u); return; }  /* 008906ff JE 0x890704 */
    c->eip = 0x8906ffu; recomp_jump(c, 0x890701u); return;
}
__attribute__((noinline)) void fn_00890701(X86 *RECOMP_CTX c) {
    {   /* 00890701 INC dword ptr [EAX + 0x60] */
        uint32_t ad_ = (c->r[0] + 0x60u);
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
    c->eip = 0x890701u; recomp_jump(c, 0x890704u); return;
}
__attribute__((noinline)) void fn_00890704(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00890704 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00890708 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0089070a MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x890712u; recomp_jump(c, 0x89072au); return; }  /* 00890712 JE 0x89072a */
    c->eip = 0x890712u; recomp_jump(c, 0x890714u); return;
}
__attribute__((noinline)) void fn_00890714(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x60u));  /* 00890714 MOV EDI,dword ptr [EAX + 0x60] */
    c->r[1] = c->r[0];  /* 00890717 MOV ECX,EAX */
    {   /* 00890719 ADD EAX,0x60 */
        uint32_t a_ = c->r[0], b_ = 0x60u;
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
    {   /* 0089071c DEC EDI */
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
    c->r[2] = c->r[7];  /* 0089071d MOV EDX,EDI */
    {   /* 0089071f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00890721 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x890723u; recomp_jump(c, 0x89072au); return; }  /* 00890723 JNE 0x89072a */
    c->eip = 0x890723u; recomp_jump(c, 0x890725u); return;
}
__attribute__((noinline)) void fn_00890725(X86 *RECOMP_CTX c) {
    {   /* 00890725 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x89072au);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x890725u; recomp_jump(c, 0x89072au); return;
}
__attribute__((noinline)) void fn_0089072a(X86 *RECOMP_CTX c) {
    {   /* 0089072a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0089072b LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0089072f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890730 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890731 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x890736u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x890731u; recomp_jump(c, 0x890736u); return;
}
__attribute__((noinline)) void fn_00890736(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 00890736 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0089073a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089073c PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089073e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890740 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x1u));  /* 00890741 MOV dword ptr [ESP + 0x38],0x1 */
    {   /* 00890749 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x89074eu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x890749u; recomp_jump(c, 0x89074eu); return;
}
__attribute__((noinline)) void fn_0089074e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0089074e MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 00890752 ADD ESP,0x14 */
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
    {   /* 00890755 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890757 CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89075cu);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x890757u; recomp_jump(c, 0x89075cu); return;
}
__attribute__((noinline)) void fn_0089075c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 0089075c MOV ECX,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0089075f MOV EAX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 00890763 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 00890766 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890767 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890768 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89076du);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x890768u; recomp_jump(c, 0x89076du); return;
}
__attribute__((noinline)) void fn_0089076d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 0089076d LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00890771 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890772 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x890777u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x890772u; recomp_jump(c, 0x890777u); return;
}
__attribute__((noinline)) void fn_00890777(X86 *RECOMP_CTX c) {
    {   /* 00890777 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 0089077a MOV EDI,EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0089077c MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00890780 CMP ECX,dword ptr [EDI] */
        uint32_t a_ = c->r[1], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x2u));  /* 00890782 MOV byte ptr [ESP + 0x24],0x2 */
    if (c->eflags_zf) { c->eip = 0x890787u; recomp_jump(c, 0x8907b2u); return; }  /* 00890787 JE 0x8907b2 */
    c->eip = 0x890787u; recomp_jump(c, 0x890789u); return;
}
__attribute__((noinline)) void fn_00890789(X86 *RECOMP_CTX c) {
    {   /* 00890789 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89078bu; recomp_jump(c, 0x8907a1u); return; }  /* 0089078b JE 0x8907a1 */
    c->eip = 0x89078bu; recomp_jump(c, 0x89078du); return;
}
__attribute__((noinline)) void fn_0089078d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[1] + 0x5cu));  /* 0089078d MOV EBX,dword ptr [ECX + 0x5c] */
    c->r[0] = (c->r[1] + 0x5cu);  /* 00890790 LEA EAX,dword ptr [ECX + 0x5c] */
    {   /* 00890793 DEC EBX */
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
    c->r[2] = c->r[3];  /* 00890794 MOV EDX,EBX */
    {   /* 00890796 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 00890798 MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x89079au; recomp_jump(c, 0x8907a1u); return; }  /* 0089079a JNE 0x8907a1 */
    c->eip = 0x89079au; recomp_jump(c, 0x89079cu); return;
}
__attribute__((noinline)) void fn_0089079c(X86 *RECOMP_CTX c) {
    {   /* 0089079c CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8907a1u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x89079cu; recomp_jump(c, 0x8907a1u); return;
}
__attribute__((noinline)) void fn_008907a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 008907a1 MOV ECX,dword ptr [EDI] */
    {   /* 008907a3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 008907a5 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x8907a9u; recomp_jump(c, 0x8907b2u); return; }  /* 008907a9 JE 0x8907b2 */
    c->eip = 0x8907a9u; recomp_jump(c, 0x8907abu); return;
}
__attribute__((noinline)) void fn_008907ab(X86 *RECOMP_CTX c) {
    {   /* 008907ab INC dword ptr [ECX + 0x5c] */
        uint32_t ad_ = (c->r[1] + 0x5cu);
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
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008907ae MOV ECX,dword ptr [ESP + 0x10] */
    c->eip = 0x8907aeu; recomp_jump(c, 0x8907b2u); return;
}
__attribute__((noinline)) void fn_008907b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008907b2 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008907b6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008907b8 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8907bdu; recomp_jump(c, 0x8907d9u); return; }  /* 008907bd JE 0x8907d9 */
    c->eip = 0x8907bdu; recomp_jump(c, 0x8907bfu); return;
}
__attribute__((noinline)) void fn_008907bf(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008907bf MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008907c2 MOV ECX,EAX */
    {   /* 008907c4 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008907c7 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008907c8 MOV EDX,EDI */
    {   /* 008907ca TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008907cc MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8907ceu; recomp_jump(c, 0x8907d5u); return; }  /* 008907ce JNE 0x8907d5 */
    c->eip = 0x8907ceu; recomp_jump(c, 0x8907d0u); return;
}
__attribute__((noinline)) void fn_008907d0(X86 *RECOMP_CTX c) {
    {   /* 008907d0 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8907d5u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8907d0u; recomp_jump(c, 0x8907d5u); return;
}
__attribute__((noinline)) void fn_008907d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008907d5 MOV ECX,dword ptr [ESP + 0x10] */
    c->eip = 0x8907d5u; recomp_jump(c, 0x8907d9u); return;
}
__attribute__((noinline)) void fn_008907d9(X86 *RECOMP_CTX c) {
    {   /* 008907d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008907db CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8907e0u);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x8907dbu; recomp_jump(c, 0x8907e0u); return;
}
__attribute__((noinline)) void fn_008907e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008907e0 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008907e4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008907e6 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008907e8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008907ea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008907eb CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8907f0u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8907ebu; recomp_jump(c, 0x8907f0u); return;
}
__attribute__((noinline)) void fn_008907f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 008907f0 MOV ECX,dword ptr [ESI + 0x70] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008907f3 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 008907f7 MOV EAX,dword ptr [ECX + 0x14] */
    {   /* 008907fa ADD ESP,0x10 */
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
    {   /* 008907fd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008907fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008907ff CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x890804u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8907ffu; recomp_jump(c, 0x890804u); return;
}
__attribute__((noinline)) void fn_00890804(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x90u));  /* 00890804 MOV ECX,dword ptr [ESI + 0x90] */
    c->r[3] = rd32((c->r[6] + 0x70u));  /* 0089080a MOV EBX,dword ptr [ESI + 0x70] */
    c->r[5] = rd32((c->r[6] + c->r[1] * 4u + 0x94u));  /* 0089080d MOV EBP,dword ptr [ESI + ECX*0x4 + 0x94] */
    c->r[7] = rd32((c->r[3] + 0x58u));  /* 00890814 MOV EDI,dword ptr [EBX + 0x58] */
    {   /* 00890817 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x890819u; recomp_jump(c, 0x89084au); return; }  /* 00890819 JE 0x89084a */
    c->eip = 0x890819u; recomp_jump(c, 0x89081bu); return;
}
__attribute__((noinline)) void fn_0089081b(X86 *RECOMP_CTX c) {
    {   /* 0089081b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89081du; recomp_jump(c, 0x890839u); return; }  /* 0089081d JE 0x890839 */
    c->eip = 0x89081du; recomp_jump(c, 0x89081fu); return;
}
__attribute__((noinline)) void fn_0089081f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0089081f LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00890822 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890823 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x890829u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x890823u; recomp_jump(c, 0x890829u); return;
}
__attribute__((noinline)) void fn_00890829(X86 *RECOMP_CTX c) {
    {   /* 00890829 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89082bu; recomp_jump(c, 0x890839u); return; }  /* 0089082b JNE 0x890839 */
    c->eip = 0x89082bu; recomp_jump(c, 0x89082du); return;
}
__attribute__((noinline)) void fn_0089082d(X86 *RECOMP_CTX c) {
    {   /* 0089082d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89082fu; recomp_jump(c, 0x890839u); return; }  /* 0089082f JE 0x890839 */
    c->eip = 0x89082fu; recomp_jump(c, 0x890831u); return;
}
__attribute__((noinline)) void fn_00890831(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00890831 MOV EAX,dword ptr [EDI] */
    {   /* 00890833 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00890835 MOV ECX,EDI */
    {   /* 00890837 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x890839u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x890837u; recomp_jump(c, 0x890839u); return;
}
__attribute__((noinline)) void fn_00890839(X86 *RECOMP_CTX c) {
    {   /* 00890839 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x58u), (uint32_t)(c->r[5]));  /* 0089083b MOV dword ptr [EBX + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x89083eu; recomp_jump(c, 0x89084au); return; }  /* 0089083e JE 0x89084a */
    c->eip = 0x89083eu; recomp_jump(c, 0x890840u); return;
}
__attribute__((noinline)) void fn_00890840(X86 *RECOMP_CTX c) {
    {   /* 00890840 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 00890843 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890844 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x89084au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x890844u; recomp_jump(c, 0x89084au); return;
}
__attribute__((noinline)) void fn_0089084a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x90u));  /* 0089084a MOV ECX,dword ptr [ESI + 0x90] */
    c->r[5] = rd32((c->r[6] + 0x70u));  /* 00890850 MOV EBP,dword ptr [ESI + 0x70] */
    c->r[3] = rd32((c->r[6] + c->r[1] * 4u + 0xa8u));  /* 00890853 MOV EBX,dword ptr [ESI + ECX*0x4 + 0xa8] */
    c->r[7] = rd32((c->r[5] + 0x44u));  /* 0089085a MOV EDI,dword ptr [EBP + 0x44] */
    {   /* 0089085d CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x89085fu; recomp_jump(c, 0x890890u); return; }  /* 0089085f JE 0x890890 */
    c->eip = 0x89085fu; recomp_jump(c, 0x890861u); return;
}
__attribute__((noinline)) void fn_00890861(X86 *RECOMP_CTX c) {
    {   /* 00890861 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x890863u; recomp_jump(c, 0x89087fu); return; }  /* 00890863 JE 0x89087f */
    c->eip = 0x890863u; recomp_jump(c, 0x890865u); return;
}
__attribute__((noinline)) void fn_00890865(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00890865 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00890868 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890869 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x89086fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x890869u; recomp_jump(c, 0x89086fu); return;
}
__attribute__((noinline)) void fn_0089086f(X86 *RECOMP_CTX c) {
    {   /* 0089086f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x890871u; recomp_jump(c, 0x89087fu); return; }  /* 00890871 JNE 0x89087f */
    c->eip = 0x890871u; recomp_jump(c, 0x890873u); return;
}
__attribute__((noinline)) void fn_00890873(X86 *RECOMP_CTX c) {
    {   /* 00890873 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x890875u; recomp_jump(c, 0x89087fu); return; }  /* 00890875 JE 0x89087f */
    c->eip = 0x890875u; recomp_jump(c, 0x890877u); return;
}
__attribute__((noinline)) void fn_00890877(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00890877 MOV EAX,dword ptr [EDI] */
    {   /* 00890879 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0089087b MOV ECX,EDI */
    {   /* 0089087d CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x89087fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89087du; recomp_jump(c, 0x89087fu); return;
}
__attribute__((noinline)) void fn_0089087f(X86 *RECOMP_CTX c) {
    {   /* 0089087f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x44u), (uint32_t)(c->r[3]));  /* 00890881 MOV dword ptr [EBP + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x890884u; recomp_jump(c, 0x890890u); return; }  /* 00890884 JE 0x890890 */
    c->eip = 0x890884u; recomp_jump(c, 0x890886u); return;
}
__attribute__((noinline)) void fn_00890886(X86 *RECOMP_CTX c) {
    {   /* 00890886 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 00890889 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089088a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x890890u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89088au; recomp_jump(c, 0x890890u); return;
}
__attribute__((noinline)) void fn_00890890(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 00890890 MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 00890893 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 00890896 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00890898 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00890899 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x89089au; recomp_jump(c, 0x8908a4u); return; }  /* 0089089a JNE 0x8908a4 */
    c->eip = 0x89089au; recomp_jump(c, 0x89089cu); return;
}
__attribute__((noinline)) void fn_0089089c(X86 *RECOMP_CTX c) {
    {   /* 0089089c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8908a1u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x89089cu; recomp_jump(c, 0x8908a1u); return;
}
__attribute__((noinline)) void fn_008908a1(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008908a1 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8908a1u; recomp_jump(c, 0x8908a4u); return;
}
__attribute__((noinline)) void fn_008908a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008908a4 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008908a7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008908a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008908ab PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008908ad CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8908b2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8908adu; recomp_jump(c, 0x8908b2u); return;
}
__attribute__((noinline)) void fn_008908b2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 008908b2 MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008908b5 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008908b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8908bau; recomp_jump(c, 0x8908c4u); return; }  /* 008908ba JNE 0x8908c4 */
    c->eip = 0x8908bau; recomp_jump(c, 0x8908bcu); return;
}
__attribute__((noinline)) void fn_008908bc(X86 *RECOMP_CTX c) {
    {   /* 008908bc CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8908c1u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8908bcu; recomp_jump(c, 0x8908c1u); return;
}
__attribute__((noinline)) void fn_008908c1(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008908c1 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8908c1u; recomp_jump(c, 0x8908c4u); return;
}
__attribute__((noinline)) void fn_008908c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008908c4 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008908c7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008908c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008908cb PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008908cd CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8908d2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8908cdu; recomp_jump(c, 0x8908d2u); return;
}
__attribute__((noinline)) void fn_008908d2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 008908d2 MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008908d5 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008908d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8908dau; recomp_jump(c, 0x8908e4u); return; }  /* 008908da JNE 0x8908e4 */
    c->eip = 0x8908dau; recomp_jump(c, 0x8908dcu); return;
}
__attribute__((noinline)) void fn_008908dc(X86 *RECOMP_CTX c) {
    {   /* 008908dc CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8908e1u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8908dcu; recomp_jump(c, 0x8908e1u); return;
}
__attribute__((noinline)) void fn_008908e1(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008908e1 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8908e1u; recomp_jump(c, 0x8908e4u); return;
}
__attribute__((noinline)) void fn_008908e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008908e4 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008908e7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008908e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008908eb PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008908ed CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8908f2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8908edu; recomp_jump(c, 0x8908f2u); return;
}
__attribute__((noinline)) void fn_008908f2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 008908f2 MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008908f5 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008908f8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8908fau; recomp_jump(c, 0x890904u); return; }  /* 008908fa JNE 0x890904 */
    c->eip = 0x8908fau; recomp_jump(c, 0x8908fcu); return;
}
__attribute__((noinline)) void fn_008908fc(X86 *RECOMP_CTX c) {
    {   /* 008908fc CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x890901u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8908fcu; recomp_jump(c, 0x890901u); return;
}
__attribute__((noinline)) void fn_00890901(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 00890901 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x890901u; recomp_jump(c, 0x890904u); return;
}
__attribute__((noinline)) void fn_00890904(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 00890904 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 00890907 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890909 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089090b PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089090d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x890912u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x89090du; recomp_jump(c, 0x890912u); return;
}
__attribute__((noinline)) void fn_00890912(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x70u));  /* 00890912 MOV ESI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00890915 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00890918 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89091au; recomp_jump(c, 0x890924u); return; }  /* 0089091a JNE 0x890924 */
    c->eip = 0x89091au; recomp_jump(c, 0x89091cu); return;
}
__attribute__((noinline)) void fn_0089091c(X86 *RECOMP_CTX c) {
    {   /* 0089091c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x890921u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x89091cu; recomp_jump(c, 0x890921u); return;
}
__attribute__((noinline)) void fn_00890921(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00890921 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x890921u; recomp_jump(c, 0x890924u); return;
}
__attribute__((noinline)) void fn_00890924(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00890924 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00890927 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890929 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089092b PUSH 0xa8 */
        uint32_t v_ = 0xa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00890930 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x890935u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x890930u; recomp_jump(c, 0x890935u); return;
}
__attribute__((noinline)) void fn_00890935(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00890935 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 00890939 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0089093b MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x890943u; recomp_jump(c, 0x89095bu); return; }  /* 00890943 JE 0x89095b */
    c->eip = 0x890943u; recomp_jump(c, 0x890945u); return;
}
__attribute__((noinline)) void fn_00890945(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x5cu));  /* 00890945 MOV ESI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 00890948 MOV ECX,EAX */
    {   /* 0089094a ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 0089094d DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[6];  /* 0089094e MOV EDX,ESI */
    {   /* 00890950 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 00890952 MOV dword ptr [EAX],ESI */
    if (!c->eflags_zf) { c->eip = 0x890954u; recomp_jump(c, 0x89095bu); return; }  /* 00890954 JNE 0x89095b */
    c->eip = 0x890954u; recomp_jump(c, 0x890956u); return;
}
__attribute__((noinline)) void fn_00890956(X86 *RECOMP_CTX c) {
    {   /* 00890956 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x89095bu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x890956u; recomp_jump(c, 0x89095bu); return;
}
__attribute__((noinline)) void fn_0089095b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0089095b MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0089095f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00890960 MOV AL,0x1 */
    {   /* 00890962 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00890963 MOV dword ptr FS:[0x0],ECX */
    {   /* 0089096a ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0089096d RET */
}
bool unit_00890007(X86* c, uint32_t va) {
    switch (va) {
    case 0x890007: fn_00890007(c); return true;
    case 0x890041: fn_00890041(c); return true;
    case 0x890060: fn_00890060(c); return true;
    case 0x89006b: fn_0089006b(c); return true;
    case 0x89007a: fn_0089007a(c); return true;
    case 0x890098: fn_00890098(c); return true;
    case 0x8900a0: fn_008900a0(c); return true;
    case 0x8900a9: fn_008900a9(c); return true;
    case 0x8900b3: fn_008900b3(c); return true;
    case 0x8900b9: fn_008900b9(c); return true;
    case 0x8900c3: fn_008900c3(c); return true;
    case 0x8900cb: fn_008900cb(c); return true;
    case 0x8900d0: fn_008900d0(c); return true;
    case 0x8900d9: fn_008900d9(c); return true;
    case 0x8900e0: fn_008900e0(c); return true;
    case 0x890113: fn_00890113(c); return true;
    case 0x89011b: fn_0089011b(c); return true;
    case 0x890124: fn_00890124(c); return true;
    case 0x89012e: fn_0089012e(c); return true;
    case 0x890134: fn_00890134(c); return true;
    case 0x89013e: fn_0089013e(c); return true;
    case 0x890143: fn_00890143(c); return true;
    case 0x89015a: fn_0089015a(c); return true;
    case 0x89015c: fn_0089015c(c); return true;
    case 0x890168: fn_00890168(c); return true;
    case 0x890184: fn_00890184(c); return true;
    case 0x890198: fn_00890198(c); return true;
    case 0x8901a1: fn_008901a1(c); return true;
    case 0x8901a5: fn_008901a5(c); return true;
    case 0x8901af: fn_008901af(c); return true;
    case 0x8901b3: fn_008901b3(c); return true;
    case 0x8901b7: fn_008901b7(c); return true;
    case 0x8901bf: fn_008901bf(c); return true;
    case 0x8901c6: fn_008901c6(c); return true;
    case 0x8901d0: fn_008901d0(c); return true;
    case 0x890228: fn_00890228(c); return true;
    case 0x890235: fn_00890235(c); return true;
    case 0x890241: fn_00890241(c); return true;
    case 0x89024b: fn_0089024b(c); return true;
    case 0x890255: fn_00890255(c); return true;
    case 0x89025f: fn_0089025f(c); return true;
    case 0x890271: fn_00890271(c); return true;
    case 0x890281: fn_00890281(c); return true;
    case 0x890285: fn_00890285(c); return true;
    case 0x89028a: fn_0089028a(c); return true;
    case 0x890292: fn_00890292(c); return true;
    case 0x890294: fn_00890294(c); return true;
    case 0x89029d: fn_0089029d(c); return true;
    case 0x8902b5: fn_008902b5(c); return true;
    case 0x8902bd: fn_008902bd(c); return true;
    case 0x8902c6: fn_008902c6(c); return true;
    case 0x8902d3: fn_008902d3(c); return true;
    case 0x8902d9: fn_008902d9(c); return true;
    case 0x8902e3: fn_008902e3(c); return true;
    case 0x8902e8: fn_008902e8(c); return true;
    case 0x8902ed: fn_008902ed(c); return true;
    case 0x890300: fn_00890300(c); return true;
    case 0x89030a: fn_0089030a(c); return true;
    case 0x89030e: fn_0089030e(c); return true;
    case 0x890312: fn_00890312(c); return true;
    case 0x890319: fn_00890319(c); return true;
    case 0x89031f: fn_0089031f(c); return true;
    case 0x89032f: fn_0089032f(c); return true;
    case 0x890340: fn_00890340(c); return true;
    case 0x890535: fn_00890535(c); return true;
    case 0x890546: fn_00890546(c); return true;
    case 0x890554: fn_00890554(c); return true;
    case 0x89056b: fn_0089056b(c); return true;
    case 0x890592: fn_00890592(c); return true;
    case 0x89059f: fn_0089059f(c); return true;
    case 0x8905a3: fn_008905a3(c); return true;
    case 0x8905ad: fn_008905ad(c); return true;
    case 0x8905b1: fn_008905b1(c); return true;
    case 0x8905b5: fn_008905b5(c); return true;
    case 0x8905bd: fn_008905bd(c); return true;
    case 0x8905c8: fn_008905c8(c); return true;
    case 0x8905d2: fn_008905d2(c); return true;
    case 0x8905e2: fn_008905e2(c); return true;
    case 0x8905f0: fn_008905f0(c); return true;
    case 0x890607: fn_00890607(c); return true;
    case 0x89062f: fn_0089062f(c); return true;
    case 0x89063b: fn_0089063b(c); return true;
    case 0x89063f: fn_0089063f(c); return true;
    case 0x890649: fn_00890649(c); return true;
    case 0x89064d: fn_0089064d(c); return true;
    case 0x890651: fn_00890651(c); return true;
    case 0x890659: fn_00890659(c); return true;
    case 0x890663: fn_00890663(c); return true;
    case 0x89066d: fn_0089066d(c); return true;
    case 0x890697: fn_00890697(c); return true;
    case 0x8906a3: fn_008906a3(c); return true;
    case 0x8906b0: fn_008906b0(c); return true;
    case 0x8906d6: fn_008906d6(c); return true;
    case 0x8906ea: fn_008906ea(c); return true;
    case 0x8906ee: fn_008906ee(c); return true;
    case 0x8906f3: fn_008906f3(c); return true;
    case 0x8906f8: fn_008906f8(c); return true;
    case 0x890701: fn_00890701(c); return true;
    case 0x890704: fn_00890704(c); return true;
    case 0x890714: fn_00890714(c); return true;
    case 0x890725: fn_00890725(c); return true;
    case 0x89072a: fn_0089072a(c); return true;
    case 0x890736: fn_00890736(c); return true;
    case 0x89074e: fn_0089074e(c); return true;
    case 0x89075c: fn_0089075c(c); return true;
    case 0x89076d: fn_0089076d(c); return true;
    case 0x890777: fn_00890777(c); return true;
    case 0x890789: fn_00890789(c); return true;
    case 0x89078d: fn_0089078d(c); return true;
    case 0x89079c: fn_0089079c(c); return true;
    case 0x8907a1: fn_008907a1(c); return true;
    case 0x8907ab: fn_008907ab(c); return true;
    case 0x8907b2: fn_008907b2(c); return true;
    case 0x8907bf: fn_008907bf(c); return true;
    case 0x8907d0: fn_008907d0(c); return true;
    case 0x8907d5: fn_008907d5(c); return true;
    case 0x8907d9: fn_008907d9(c); return true;
    case 0x8907e0: fn_008907e0(c); return true;
    case 0x8907f0: fn_008907f0(c); return true;
    case 0x890804: fn_00890804(c); return true;
    case 0x89081b: fn_0089081b(c); return true;
    case 0x89081f: fn_0089081f(c); return true;
    case 0x890829: fn_00890829(c); return true;
    case 0x89082d: fn_0089082d(c); return true;
    case 0x890831: fn_00890831(c); return true;
    case 0x890839: fn_00890839(c); return true;
    case 0x890840: fn_00890840(c); return true;
    case 0x89084a: fn_0089084a(c); return true;
    case 0x890861: fn_00890861(c); return true;
    case 0x890865: fn_00890865(c); return true;
    case 0x89086f: fn_0089086f(c); return true;
    case 0x890873: fn_00890873(c); return true;
    case 0x890877: fn_00890877(c); return true;
    case 0x89087f: fn_0089087f(c); return true;
    case 0x890886: fn_00890886(c); return true;
    case 0x890890: fn_00890890(c); return true;
    case 0x89089c: fn_0089089c(c); return true;
    case 0x8908a1: fn_008908a1(c); return true;
    case 0x8908a4: fn_008908a4(c); return true;
    case 0x8908b2: fn_008908b2(c); return true;
    case 0x8908bc: fn_008908bc(c); return true;
    case 0x8908c1: fn_008908c1(c); return true;
    case 0x8908c4: fn_008908c4(c); return true;
    case 0x8908d2: fn_008908d2(c); return true;
    case 0x8908dc: fn_008908dc(c); return true;
    case 0x8908e1: fn_008908e1(c); return true;
    case 0x8908e4: fn_008908e4(c); return true;
    case 0x8908f2: fn_008908f2(c); return true;
    case 0x8908fc: fn_008908fc(c); return true;
    case 0x890901: fn_00890901(c); return true;
    case 0x890904: fn_00890904(c); return true;
    case 0x890912: fn_00890912(c); return true;
    case 0x89091c: fn_0089091c(c); return true;
    case 0x890921: fn_00890921(c); return true;
    case 0x890924: fn_00890924(c); return true;
    case 0x890935: fn_00890935(c); return true;
    case 0x890945: fn_00890945(c); return true;
    case 0x890956: fn_00890956(c); return true;
    case 0x89095b: fn_0089095b(c); return true;
    default: return false;
    }
}
