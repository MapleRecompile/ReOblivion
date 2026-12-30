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
__attribute__((noinline)) void fn_006458ce(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 006458ce FLD float ptr [ESP + 0xc] */
    {   /* 006458d2 FCOMP float ptr [ESP + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006458d6 FNSTSW AX */
    {   /* 006458d8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6458dbu; recomp_jump(c, 0x6458eeu); return; }  /* 006458db JNE 0x6458ee */
    c->eip = 0x6458dbu; recomp_jump(c, 0x6458ddu); return;
}
__attribute__((noinline)) void fn_006458dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006458dd MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 006458e1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006458e2 MOV ECX,EDI */
    {   /* 006458e4 CALL 0x4ceda0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6458e9u);
        recomp_call(c, 0x4ceda0u);
    }
    c->eip = 0x6458e4u; recomp_jump(c, 0x6458e9u); return;
}
__attribute__((noinline)) void fn_006458e9(X86 *RECOMP_CTX c) {
    {   /* 006458e9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006458ea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006458eb RET 0x4 */
}
__attribute__((noinline)) void fn_006458ee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 006458ee MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 006458f2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006458f3 MOV ECX,EDI */
    {   /* 006458f5 CALL 0x4ceda0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6458fau);
        recomp_call(c, 0x4ceda0u);
    }
    c->eip = 0x6458f5u; recomp_jump(c, 0x6458fau); return;
}
__attribute__((noinline)) void fn_006458fa(X86 *RECOMP_CTX c) {
    {   /* 006458fa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006458fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006458fc RET 0x4 */
}
__attribute__((noinline)) void fn_00645900(X86 *RECOMP_CTX c) {
    {   /* 00645900 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00645901 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645903 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00645906 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645908u; recomp_jump(c, 0x645910u); return; }  /* 00645908 JE 0x645910 */
    c->eip = 0x645908u; recomp_jump(c, 0x64590au); return;
}
__attribute__((noinline)) void fn_0064590a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0064590a MOV EAX,dword ptr [ECX] */
    {   /* 0064590c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064590e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x645910u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64590eu; recomp_jump(c, 0x645910u); return;
}
__attribute__((noinline)) void fn_00645910(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x58u), (uint32_t)(0x0u));  /* 00645910 MOV dword ptr [ESI + 0x58],0x0 */
    {   /* 00645917 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00645918 RET */
}
__attribute__((noinline)) void fn_00645920(X86 *RECOMP_CTX c) {
    {   /* 00645920 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 00645921 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 00645925 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645926 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645927 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00645928 MOV EDI,ECX */
    {   /* 0064592a CALL 0x4d7260 */
        c->r[4] -= 4; wr32(c->r[4], 0x64592fu);
        recomp_call(c, 0x4d7260u);
    }
    c->eip = 0x64592au; recomp_jump(c, 0x64592fu); return;
}
__attribute__((noinline)) void fn_0064592f(X86 *RECOMP_CTX c) {
    {   /* 0064592f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = (c->r[6] & 0xffff0000u) | (((uint16_t)c->r[0]) & 0xffffu);  /* 00645931 MOV SI,AX */
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 00645934 MOV EAX,dword ptr [EDI + 0x58] */
    {   /* 00645937 INC ESI */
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
    {   /* 00645938 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64593au; recomp_jump(c, 0x64594au); return; }  /* 0064593a JE 0x64594a */
    c->eip = 0x64593au; recomp_jump(c, 0x64593cu); return;
}
__attribute__((noinline)) void fn_0064593c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0064593c MOV ECX,EAX */
    c->r[0] = rd32(c->r[1]);  /* 0064593e MOV EAX,dword ptr [ECX] */
    {   /* 00645940 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645941 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645942 CALL dword ptr [EAX + 0x3ec] */
        uint32_t t_ = rd32((c->r[0] + 0x3ecu));
        c->r[4] -= 4; wr32(c->r[4], 0x645948u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645942u; recomp_jump(c, 0x645948u); return;
}
__attribute__((noinline)) void fn_00645948(X86 *RECOMP_CTX c) {
    {   /* 00645948 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    c->eip = 0x645948u; recomp_jump(c, 0x64594au); return;
}
__attribute__((noinline)) void fn_0064594a(X86 *RECOMP_CTX c) {
    {   /* 0064594a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 0064594b MOV AX,SI */
    {   /* 0064594e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0064594f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00645950 RET 0x4 */
}
__attribute__((noinline)) void fn_00645960(X86 *RECOMP_CTX c) {
    {   /* 00645960 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645961 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00645962 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 00645964 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 00645967 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00645969 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xbu), (uint8_t)(0xffu));  /* 0064596a MOV byte ptr [ESP + 0xb],0xff */
    if (c->eflags_zf) { c->eip = 0x64596fu; recomp_jump(c, 0x64597cu); return; }  /* 0064596f JE 0x64597c */
    c->eip = 0x64596fu; recomp_jump(c, 0x645971u); return;
}
__attribute__((noinline)) void fn_00645971(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00645971 MOV ECX,EAX */
    c->r[0] = rd32(c->r[1]);  /* 00645973 MOV EAX,dword ptr [ECX] */
    {   /* 00645975 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x645978u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645975u; recomp_jump(c, 0x645978u); return;
}
__attribute__((noinline)) void fn_00645978(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0xbu), (uint8_t)((uint8_t)c->r[0]));  /* 00645978 MOV byte ptr [ESP + 0xb],AL */
    c->eip = 0x645978u; recomp_jump(c, 0x64597cu); return;
}
__attribute__((noinline)) void fn_0064597c(X86 *RECOMP_CTX c) {
    {   /* 0064597c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xfu);  /* 0064597e LEA ECX,dword ptr [ESP + 0xf] */
    {   /* 00645982 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645983 MOV ECX,ESI */
    {   /* 00645985 CALL 0x464c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x64598au);
        recomp_call(c, 0x464c20u);
    }
    c->eip = 0x645985u; recomp_jump(c, 0x64598au); return;
}
__attribute__((noinline)) void fn_0064598a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0064598a MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0064598e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0064598f MOV ECX,ESI */
    {   /* 00645991 CALL 0x4d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x645996u);
        recomp_call(c, 0x4d7390u);
    }
    c->eip = 0x645991u; recomp_jump(c, 0x645996u); return;
}
__attribute__((noinline)) void fn_00645996(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 00645996 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 00645999 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64599bu; recomp_jump(c, 0x6459a9u); return; }  /* 0064599b JE 0x6459a9 */
    c->eip = 0x64599bu; recomp_jump(c, 0x64599du); return;
}
__attribute__((noinline)) void fn_0064599d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0064599d MOV ECX,EAX */
    c->r[2] = rd32(c->r[1]);  /* 0064599f MOV EDX,dword ptr [ECX] */
    {   /* 006459a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006459a2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006459a3 CALL dword ptr [EDX + 0x3f0] */
        uint32_t t_ = rd32((c->r[2] + 0x3f0u));
        c->r[4] -= 4; wr32(c->r[4], 0x6459a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6459a3u; recomp_jump(c, 0x6459a9u); return;
}
__attribute__((noinline)) void fn_006459a9(X86 *RECOMP_CTX c) {
    {   /* 006459a9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006459aa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006459ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006459ac RET 0x4 */
}
__attribute__((noinline)) void fn_006459b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006459b0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006459b6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006459b8 PUSH 0x984b0c */
        uint32_t v_ = 0x984b0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006459bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006459be MOV dword ptr FS:[0x0],ESP */
    {   /* 006459c5 SUB ESP,0x8 */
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
    {   /* 006459c8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006459c9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006459ca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006459cb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x13u);  /* 006459cd LEA EAX,dword ptr [ESP + 0x13] */
    {   /* 006459d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006459d2 MOV ESI,ECX */
    {   /* 006459d4 CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x6459d9u);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x6459d4u; recomp_jump(c, 0x6459d9u); return;
}
__attribute__((noinline)) void fn_006459d9(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + 0xfu)));  /* 006459d9 MOVSX EAX,byte ptr [ESP + 0xf] */
    {   /* 006459de INC EAX */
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
    {   /* 006459df CMP EAX,0x4 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x6459e2u; recomp_jump(c, 0x645ba2u); return; }  /* 006459e2 JA 0x645ba2 */
    c->eip = 0x6459e2u; recomp_jump(c, 0x6459e8u); return;
}
__attribute__((noinline)) void fn_006459e8(X86 *RECOMP_CTX c) {
    {   /* 006459e8 JMP dword ptr [EAX*0x4 + 0x645c14] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x645c14u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_006459ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 006459ef MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 006459f2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6459f4u; recomp_jump(c, 0x645ba2u); return; }  /* 006459f4 JE 0x645ba2 */
    c->eip = 0x6459f4u; recomp_jump(c, 0x6459fau); return;
}
__attribute__((noinline)) void fn_006459fa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 006459fa MOV EDX,dword ptr [ECX] */
    {   /* 006459fc CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6459ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6459fcu; recomp_jump(c, 0x6459ffu); return;
}
__attribute__((noinline)) void fn_006459ff(X86 *RECOMP_CTX c) {
    {   /* 006459ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645a00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 00645a01 MOV ECX,0xae4c60 */
    {   /* 00645a06 CALL 0x65ed20 */
        c->r[4] -= 4; wr32(c->r[4], 0x645a0bu);
        recomp_call(c, 0x65ed20u);
    }
    c->eip = 0x645a06u; recomp_jump(c, 0x645a0bu); return;
}
__attribute__((noinline)) void fn_00645a0b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645a0b MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00645a0e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645a10u; recomp_jump(c, 0x645a18u); return; }  /* 00645a10 JE 0x645a18 */
    c->eip = 0x645a10u; recomp_jump(c, 0x645a12u); return;
}
__attribute__((noinline)) void fn_00645a12(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00645a12 MOV EAX,dword ptr [ECX] */
    {   /* 00645a14 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645a16 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x645a18u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645a16u; recomp_jump(c, 0x645a18u); return;
}
__attribute__((noinline)) void fn_00645a18(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x58u), (uint32_t)(0x0u));  /* 00645a18 MOV dword ptr [ESI + 0x58],0x0 */
    c->eip = 0x645a1fu; recomp_jump(c, 0x645ba2u); return;  /* 00645a1f JMP 0x645ba2 */
}
__attribute__((noinline)) void fn_00645a24(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645a24 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00645a27 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645a29u; recomp_jump(c, 0x645a47u); return; }  /* 00645a29 JE 0x645a47 */
    c->eip = 0x645a29u; recomp_jump(c, 0x645a2bu); return;
}
__attribute__((noinline)) void fn_00645a2b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00645a2b MOV EDX,dword ptr [ECX] */
    {   /* 00645a2d CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x645a30u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645a2du; recomp_jump(c, 0x645a30u); return;
}
__attribute__((noinline)) void fn_00645a30(X86 *RECOMP_CTX c) {
    {   /* 00645a30 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645a32u; recomp_jump(c, 0x645ba2u); return; }  /* 00645a32 JE 0x645ba2 */
    c->eip = 0x645a32u; recomp_jump(c, 0x645a38u); return;
}
__attribute__((noinline)) void fn_00645a38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00645a38 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00645a3a MOV ECX,ESI */
    {   /* 00645a3c CALL dword ptr [EAX + 0x1a4] */
        uint32_t t_ = rd32((c->r[0] + 0x1a4u));
        c->r[4] -= 4; wr32(c->r[4], 0x645a42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645a3cu; recomp_jump(c, 0x645a42u); return;
}
__attribute__((noinline)) void fn_00645a42(X86 *RECOMP_CTX c) {
    c->eip = 0x645a42u; recomp_jump(c, 0x645ba2u); return;  /* 00645a42 JMP 0x645ba2 */
}
__attribute__((noinline)) void fn_00645a47(X86 *RECOMP_CTX c) {
    {   /* 00645a47 PUSH 0x2ec */
        uint32_t v_ = 0x2ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645a4c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645a51u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x645a4cu; recomp_jump(c, 0x645a51u); return;
}
__attribute__((noinline)) void fn_00645a51(X86 *RECOMP_CTX c) {
    {   /* 00645a51 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00645a54 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00645a58 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 00645a5a MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x645a62u; recomp_jump(c, 0x645a78u); return; }  /* 00645a62 JE 0x645a78 */
    c->eip = 0x645a62u; recomp_jump(c, 0x645a64u); return;
}
__attribute__((noinline)) void fn_00645a64(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00645a64 MOV ECX,EAX */
    {   /* 00645a66 CALL 0x61b7b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645a6bu);
        recomp_call(c, 0x61b7b0u);
    }
    c->eip = 0x645a66u; recomp_jump(c, 0x645a6bu); return;
}
__attribute__((noinline)) void fn_00645a6b(X86 *RECOMP_CTX c) {
    {   /* 00645a6b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645a6d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645a6f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645a71 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x645a73u; recomp_jump(c, 0x645b8cu); return;  /* 00645a73 JMP 0x645b8c */
}
__attribute__((noinline)) void fn_00645a78(X86 *RECOMP_CTX c) {
    {   /* 00645a78 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00645a7a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645a7b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645a7c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645a7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x645a7eu; recomp_jump(c, 0x645b8cu); return;  /* 00645a7e JMP 0x645b8c */
}
__attribute__((noinline)) void fn_00645a83(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645a83 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00645a86 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645a88u; recomp_jump(c, 0x645aa7u); return; }  /* 00645a88 JE 0x645aa7 */
    c->eip = 0x645a88u; recomp_jump(c, 0x645a8au); return;
}
__attribute__((noinline)) void fn_00645a8a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00645a8a MOV EDX,dword ptr [ECX] */
    {   /* 00645a8c CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x645a8fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645a8cu; recomp_jump(c, 0x645a8fu); return;
}
__attribute__((noinline)) void fn_00645a8f(X86 *RECOMP_CTX c) {
    {   /* 00645a8f CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x645a92u; recomp_jump(c, 0x645ba2u); return; }  /* 00645a92 JE 0x645ba2 */
    c->eip = 0x645a92u; recomp_jump(c, 0x645a98u); return;
}
__attribute__((noinline)) void fn_00645a98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00645a98 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00645a9a MOV ECX,ESI */
    {   /* 00645a9c CALL dword ptr [EAX + 0x1b0] */
        uint32_t t_ = rd32((c->r[0] + 0x1b0u));
        c->r[4] -= 4; wr32(c->r[4], 0x645aa2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645a9cu; recomp_jump(c, 0x645aa2u); return;
}
__attribute__((noinline)) void fn_00645aa2(X86 *RECOMP_CTX c) {
    c->eip = 0x645aa2u; recomp_jump(c, 0x645ba2u); return;  /* 00645aa2 JMP 0x645ba2 */
}
__attribute__((noinline)) void fn_00645aa7(X86 *RECOMP_CTX c) {
    {   /* 00645aa7 PUSH 0x18c */
        uint32_t v_ = 0x18cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645aac CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645ab1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x645aacu; recomp_jump(c, 0x645ab1u); return;
}
__attribute__((noinline)) void fn_00645ab1(X86 *RECOMP_CTX c) {
    {   /* 00645ab1 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00645ab4 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00645ab8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 00645aba MOV dword ptr [ESP + 0x1c],0x1 */
    if (c->eflags_zf) { c->eip = 0x645ac2u; recomp_jump(c, 0x645ad8u); return; }  /* 00645ac2 JE 0x645ad8 */
    c->eip = 0x645ac2u; recomp_jump(c, 0x645ac4u); return;
}
__attribute__((noinline)) void fn_00645ac4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00645ac4 MOV ECX,EAX */
    {   /* 00645ac6 CALL 0x639fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645acbu);
        recomp_call(c, 0x639fa0u);
    }
    c->eip = 0x645ac6u; recomp_jump(c, 0x645acbu); return;
}
__attribute__((noinline)) void fn_00645acb(X86 *RECOMP_CTX c) {
    {   /* 00645acb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645acd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645acf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645ad1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x645ad3u; recomp_jump(c, 0x645b8cu); return;  /* 00645ad3 JMP 0x645b8c */
}
__attribute__((noinline)) void fn_00645ad8(X86 *RECOMP_CTX c) {
    {   /* 00645ad8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00645ada PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645adb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645adc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645add PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x645adfu; recomp_jump(c, 0x645b8cu); return;  /* 00645adf JMP 0x645b8c */
}
__attribute__((noinline)) void fn_00645ae4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645ae4 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00645ae7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645ae9u; recomp_jump(c, 0x645b08u); return; }  /* 00645ae9 JE 0x645b08 */
    c->eip = 0x645ae9u; recomp_jump(c, 0x645aebu); return;
}
__attribute__((noinline)) void fn_00645aeb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00645aeb MOV EDX,dword ptr [ECX] */
    {   /* 00645aed CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x645af0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645aedu; recomp_jump(c, 0x645af0u); return;
}
__attribute__((noinline)) void fn_00645af0(X86 *RECOMP_CTX c) {
    {   /* 00645af0 CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x645af3u; recomp_jump(c, 0x645ba2u); return; }  /* 00645af3 JE 0x645ba2 */
    c->eip = 0x645af3u; recomp_jump(c, 0x645af9u); return;
}
__attribute__((noinline)) void fn_00645af9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00645af9 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00645afb MOV ECX,ESI */
    {   /* 00645afd CALL dword ptr [EAX + 0x1ac] */
        uint32_t t_ = rd32((c->r[0] + 0x1acu));
        c->r[4] -= 4; wr32(c->r[4], 0x645b03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645afdu; recomp_jump(c, 0x645b03u); return;
}
__attribute__((noinline)) void fn_00645b03(X86 *RECOMP_CTX c) {
    c->eip = 0x645b03u; recomp_jump(c, 0x645ba2u); return;  /* 00645b03 JMP 0x645ba2 */
}
__attribute__((noinline)) void fn_00645b08(X86 *RECOMP_CTX c) {
    {   /* 00645b08 PUSH 0xa8 */
        uint32_t v_ = 0xa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b0d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645b12u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x645b0du; recomp_jump(c, 0x645b12u); return;
}
__attribute__((noinline)) void fn_00645b12(X86 *RECOMP_CTX c) {
    {   /* 00645b12 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00645b15 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00645b19 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x2u));  /* 00645b1b MOV dword ptr [ESP + 0x1c],0x2 */
    if (c->eflags_zf) { c->eip = 0x645b23u; recomp_jump(c, 0x645b36u); return; }  /* 00645b23 JE 0x645b36 */
    c->eip = 0x645b23u; recomp_jump(c, 0x645b25u); return;
}
__attribute__((noinline)) void fn_00645b25(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00645b25 MOV ECX,EAX */
    {   /* 00645b27 CALL 0x6441a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645b2cu);
        recomp_call(c, 0x6441a0u);
    }
    c->eip = 0x645b27u; recomp_jump(c, 0x645b2cu); return;
}
__attribute__((noinline)) void fn_00645b2c(X86 *RECOMP_CTX c) {
    {   /* 00645b2c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b2e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b32 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x645b34u; recomp_jump(c, 0x645b8cu); return;  /* 00645b34 JMP 0x645b8c */
}
__attribute__((noinline)) void fn_00645b36(X86 *RECOMP_CTX c) {
    {   /* 00645b36 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00645b38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b39 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b3b PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x645b3du; recomp_jump(c, 0x645b8cu); return;  /* 00645b3d JMP 0x645b8c */
}
__attribute__((noinline)) void fn_00645b3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645b3f MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00645b42 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645b44u; recomp_jump(c, 0x645b5cu); return; }  /* 00645b44 JE 0x645b5c */
    c->eip = 0x645b44u; recomp_jump(c, 0x645b46u); return;
}
__attribute__((noinline)) void fn_00645b46(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00645b46 MOV EDX,dword ptr [ECX] */
    {   /* 00645b48 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x645b4bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645b48u; recomp_jump(c, 0x645b4bu); return;
}
__attribute__((noinline)) void fn_00645b4b(X86 *RECOMP_CTX c) {
    {   /* 00645b4b CMP EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x645b4eu; recomp_jump(c, 0x645ba2u); return; }  /* 00645b4e JE 0x645ba2 */
    c->eip = 0x645b4eu; recomp_jump(c, 0x645b50u); return;
}
__attribute__((noinline)) void fn_00645b50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00645b50 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00645b52 MOV ECX,ESI */
    {   /* 00645b54 CALL dword ptr [EAX + 0x1a8] */
        uint32_t t_ = rd32((c->r[0] + 0x1a8u));
        c->r[4] -= 4; wr32(c->r[4], 0x645b5au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645b54u; recomp_jump(c, 0x645b5au); return;
}
__attribute__((noinline)) void fn_00645b5a(X86 *RECOMP_CTX c) {
    c->eip = 0x645b5au; recomp_jump(c, 0x645ba2u); return;  /* 00645b5a JMP 0x645ba2 */
}
__attribute__((noinline)) void fn_00645b5c(X86 *RECOMP_CTX c) {
    {   /* 00645b5c PUSH 0x90 */
        uint32_t v_ = 0x90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b61 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645b66u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x645b61u; recomp_jump(c, 0x645b66u); return;
}
__attribute__((noinline)) void fn_00645b66(X86 *RECOMP_CTX c) {
    {   /* 00645b66 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00645b69 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00645b6d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3u));  /* 00645b6f MOV dword ptr [ESP + 0x1c],0x3 */
    if (c->eflags_zf) { c->eip = 0x645b77u; recomp_jump(c, 0x645b82u); return; }  /* 00645b77 JE 0x645b82 */
    c->eip = 0x645b77u; recomp_jump(c, 0x645b79u); return;
}
__attribute__((noinline)) void fn_00645b79(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00645b79 MOV ECX,EAX */
    {   /* 00645b7b CALL 0x632d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x645b80u);
        recomp_call(c, 0x632d70u);
    }
    c->eip = 0x645b7bu; recomp_jump(c, 0x645b80u); return;
}
__attribute__((noinline)) void fn_00645b80(X86 *RECOMP_CTX c) {
    c->eip = 0x645b80u; recomp_jump(c, 0x645b84u); return;  /* 00645b80 JMP 0x645b84 */
}
__attribute__((noinline)) void fn_00645b82(X86 *RECOMP_CTX c) {
    {   /* 00645b82 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x645b82u; recomp_jump(c, 0x645b84u); return;
}
__attribute__((noinline)) void fn_00645b84(X86 *RECOMP_CTX c) {
    {   /* 00645b84 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b86 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b88 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645b8a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x645b8au; recomp_jump(c, 0x645b8cu); return;
}
__attribute__((noinline)) void fn_00645b8c(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4c60u;  /* 00645b8c MOV ECX,0xae4c60 */
    {   /* 00645b91 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[0]));  /* 00645b92 MOV dword ptr [ESI + 0x58],EAX */
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 00645b95 MOV dword ptr [ESP + 0x30],0xffffffff */
    {   /* 00645b9d CALL 0x65e180 */
        c->r[4] -= 4; wr32(c->r[4], 0x645ba2u);
        recomp_call(c, 0x65e180u);
    }
    c->eip = 0x645b9du; recomp_jump(c, 0x645ba2u); return;
}
__attribute__((noinline)) void fn_00645ba2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00645ba2 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00645ba4 MOV ECX,ESI */
    {   /* 00645ba6 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x645bacu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645ba6u; recomp_jump(c, 0x645bacu); return;
}
__attribute__((noinline)) void fn_00645bac(X86 *RECOMP_CTX c) {
    {   /* 00645bac TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645baeu; recomp_jump(c, 0x645bddu); return; }  /* 00645bae JE 0x645bdd */
    c->eip = 0x645baeu; recomp_jump(c, 0x645bb0u); return;
}
__attribute__((noinline)) void fn_00645bb0(X86 *RECOMP_CTX c) {
    {   /* 00645bb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645bb2 MOV ECX,ESI */
    {   /* 00645bb4 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645bb9u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x645bb4u; recomp_jump(c, 0x645bb9u); return;
}
__attribute__((noinline)) void fn_00645bb9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 00645bb9 MOV ECX,dword ptr [0xad51b0] */
    {   /* 00645bbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645bc0 CALL 0x43a7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645bc5u);
        recomp_call(c, 0x43a7e0u);
    }
    c->eip = 0x645bc0u; recomp_jump(c, 0x645bc5u); return;
}
__attribute__((noinline)) void fn_00645bc5(X86 *RECOMP_CTX c) {
    {   /* 00645bc5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645bc7u; recomp_jump(c, 0x645bd1u); return; }  /* 00645bc7 JE 0x645bd1 */
    c->eip = 0x645bc7u; recomp_jump(c, 0x645bc9u); return;
}
__attribute__((noinline)) void fn_00645bc9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 00645bc9 MOV AL,byte ptr [ESP + 0xf] */
    {   /* 00645bcd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645bcfu; recomp_jump(c, 0x645bddu); return; }  /* 00645bcf JE 0x645bdd */
    c->eip = 0x645bcfu; recomp_jump(c, 0x645bd1u); return;
}
__attribute__((noinline)) void fn_00645bd1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00645bd1 MOV EAX,dword ptr [ESI] */
    {   /* 00645bd3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645bd5 MOV ECX,ESI */
    {   /* 00645bd7 CALL dword ptr [EAX + 0x150] */
        uint32_t t_ = rd32((c->r[0] + 0x150u));
        c->r[4] -= 4; wr32(c->r[4], 0x645bddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645bd7u; recomp_jump(c, 0x645bddu); return;
}
__attribute__((noinline)) void fn_00645bdd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 00645bdd MOV EDI,dword ptr [ESP + 0x28] */
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 00645be1 MOV EBP,dword ptr [ESP + 0x24] */
    {   /* 00645be5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645be6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645be7 MOV ECX,ESI */
    {   /* 00645be9 CALL 0x4d75a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645beeu);
        recomp_call(c, 0x4d75a0u);
    }
    c->eip = 0x645be9u; recomp_jump(c, 0x645beeu); return;
}
__attribute__((noinline)) void fn_00645bee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645bee MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00645bf1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645bf3u; recomp_jump(c, 0x645c00u); return; }  /* 00645bf3 JE 0x645c00 */
    c->eip = 0x645bf3u; recomp_jump(c, 0x645bf5u); return;
}
__attribute__((noinline)) void fn_00645bf5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00645bf5 MOV EDX,dword ptr [ECX] */
    {   /* 00645bf7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645bf8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645bf9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645bfa CALL dword ptr [EDX + 0x3f4] */
        uint32_t t_ = rd32((c->r[2] + 0x3f4u));
        c->r[4] -= 4; wr32(c->r[4], 0x645c00u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645bfau; recomp_jump(c, 0x645c00u); return;
}
__attribute__((noinline)) void fn_00645c00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00645c00 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00645c04 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00645c05 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00645c06 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00645c07 MOV dword ptr FS:[0x0],ECX */
    {   /* 00645c0e ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00645c11 RET 0x8 */
}
__attribute__((noinline)) void fn_00645c30(X86 *RECOMP_CTX c) {
    {   /* 00645c30 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 00645c31 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 00645c35 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645c36 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00645c37 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00645c3b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645c3c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00645c3d MOV ESI,ECX */
    {   /* 00645c3f CALL 0x4cffa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645c44u);
        recomp_call(c, 0x4cffa0u);
    }
    c->eip = 0x645c3fu; recomp_jump(c, 0x645c44u); return;
}
__attribute__((noinline)) void fn_00645c44(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 00645c44 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 00645c47 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645c49u; recomp_jump(c, 0x645c58u); return; }  /* 00645c49 JE 0x645c58 */
    c->eip = 0x645c49u; recomp_jump(c, 0x645c4bu); return;
}
__attribute__((noinline)) void fn_00645c4b(X86 *RECOMP_CTX c) {
    {   /* 00645c4b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00645c4c MOV ECX,EAX */
    c->r[0] = rd32(c->r[1]);  /* 00645c4e MOV EAX,dword ptr [ECX] */
    {   /* 00645c50 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645c51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645c52 CALL dword ptr [EAX + 0x3f8] */
        uint32_t t_ = rd32((c->r[0] + 0x3f8u));
        c->r[4] -= 4; wr32(c->r[4], 0x645c58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645c52u; recomp_jump(c, 0x645c58u); return;
}
__attribute__((noinline)) void fn_00645c58(X86 *RECOMP_CTX c) {
    {   /* 00645c58 TEST EDI,0x40000000 */
        uint32_t r_ = (c->r[7] & 0x40000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x645c5eu; recomp_jump(c, 0x645c68u); return; }  /* 00645c5e JNE 0x645c68 */
    c->eip = 0x645c5eu; recomp_jump(c, 0x645c60u); return;
}
__attribute__((noinline)) void fn_00645c60(X86 *RECOMP_CTX c) {
    {   /* 00645c60 TEST EBX,0x40000000 */
        uint32_t r_ = (c->r[3] & 0x40000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645c66u; recomp_jump(c, 0x645c88u); return; }  /* 00645c66 JE 0x645c88 */
    c->eip = 0x645c66u; recomp_jump(c, 0x645c68u); return;
}
__attribute__((noinline)) void fn_00645c68(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00645c68 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = c->r[0];  /* 00645c6b MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0xbu);  /* 00645c6d SHR ECX,0xb */
    {   /* 00645c70 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x645c73u; recomp_jump(c, 0x645c7cu); return; }  /* 00645c73 JNE 0x645c7c */
    c->eip = 0x645c73u; recomp_jump(c, 0x645c75u); return;
}
__attribute__((noinline)) void fn_00645c75(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 00645c75 SHR EAX,0x5 */
    {   /* 00645c78 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645c7au; recomp_jump(c, 0x645c88u); return; }  /* 00645c7a JE 0x645c88 */
    c->eip = 0x645c7au; recomp_jump(c, 0x645c7cu); return;
}
__attribute__((noinline)) void fn_00645c7c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00645c7c MOV EDX,dword ptr [ESI] */
    {   /* 00645c7e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645c80 MOV ECX,ESI */
    {   /* 00645c82 CALL dword ptr [EDX + 0x150] */
        uint32_t t_ = rd32((c->r[2] + 0x150u));
        c->r[4] -= 4; wr32(c->r[4], 0x645c88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645c82u; recomp_jump(c, 0x645c88u); return;
}
__attribute__((noinline)) void fn_00645c88(X86 *RECOMP_CTX c) {
    {   /* 00645c88 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00645c89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00645c8a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00645c8b RET 0x8 */
}
__attribute__((noinline)) void fn_00645c90(X86 *RECOMP_CTX c) {
    {   /* 00645c90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645c91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00645c92 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00645c96 TEST EDI,0x8000000 */
        uint32_t r_ = (c->r[7] & 0x8000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 00645c9c MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x645c9eu; recomp_jump(c, 0x645cbcu); return; }  /* 00645c9e JE 0x645cbc */
    c->eip = 0x645c9eu; recomp_jump(c, 0x645ca0u); return;
}
__attribute__((noinline)) void fn_00645ca0(X86 *RECOMP_CTX c) {
    {   /* 00645ca0 CALL 0x4d5cf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645ca5u);
        recomp_call(c, 0x4d5cf0u);
    }
    c->eip = 0x645ca0u; recomp_jump(c, 0x645ca5u); return;
}
__attribute__((noinline)) void fn_00645ca5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00645ca5 MOV ECX,ESI */
    {   /* 00645ca7 CALL 0x4d63f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645cacu);
        recomp_call(c, 0x4d63f0u);
    }
    c->eip = 0x645ca7u; recomp_jump(c, 0x645cacu); return;
}
__attribute__((noinline)) void fn_00645cac(X86 *RECOMP_CTX c) {
    {   /* 00645cac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645cae MOV ECX,ESI */
    {   /* 00645cb0 CALL 0x4d6010 */
        c->r[4] -= 4; wr32(c->r[4], 0x645cb5u);
        recomp_call(c, 0x4d6010u);
    }
    c->eip = 0x645cb0u; recomp_jump(c, 0x645cb5u); return;
}
__attribute__((noinline)) void fn_00645cb5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00645cb5 MOV ECX,ESI */
    {   /* 00645cb7 CALL 0x4d61c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645cbcu);
        recomp_call(c, 0x4d61c0u);
    }
    c->eip = 0x645cb7u; recomp_jump(c, 0x645cbcu); return;
}
__attribute__((noinline)) void fn_00645cbc(X86 *RECOMP_CTX c) {
    {   /* 00645cbc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645cbd MOV ECX,ESI */
    {   /* 00645cbf CALL 0x4d7a30 */
        c->r[4] -= 4; wr32(c->r[4], 0x645cc4u);
        recomp_call(c, 0x4d7a30u);
    }
    c->eip = 0x645cbfu; recomp_jump(c, 0x645cc4u); return;
}
__attribute__((noinline)) void fn_00645cc4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645cc4 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00645cc7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645cc9u; recomp_jump(c, 0x645cd5u); return; }  /* 00645cc9 JE 0x645cd5 */
    c->eip = 0x645cc9u; recomp_jump(c, 0x645ccbu); return;
}
__attribute__((noinline)) void fn_00645ccb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00645ccb MOV EAX,dword ptr [ECX] */
    {   /* 00645ccd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645cce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645ccf CALL dword ptr [EAX + 0x400] */
        uint32_t t_ = rd32((c->r[0] + 0x400u));
        c->r[4] -= 4; wr32(c->r[4], 0x645cd5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645ccfu; recomp_jump(c, 0x645cd5u); return;
}
__attribute__((noinline)) void fn_00645cd5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00645cd5 MOV ECX,dword ptr [0xad7800] */
    c->r[0] = rd32((c->r[1] + 0x48u));  /* 00645cdb MOV EAX,dword ptr [ECX + 0x48] */
    {   /* 00645cde CMP EAX,0x60000000 */
        uint32_t a_ = c->r[0], b_ = 0x60000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645ce3u; recomp_jump(c, 0x645cecu); return; }  /* 00645ce3 JE 0x645cec */
    c->eip = 0x645ce3u; recomp_jump(c, 0x645ce5u); return;
}
__attribute__((noinline)) void fn_00645ce5(X86 *RECOMP_CTX c) {
    {   /* 00645ce5 CMP EAX,0x7ffff080 */
        uint32_t a_ = c->r[0], b_ = 0x7ffff080u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x645ceau; recomp_jump(c, 0x645d37u); return; }  /* 00645cea JNE 0x645d37 */
    c->eip = 0x645ceau; recomp_jump(c, 0x645cecu); return;
}
__attribute__((noinline)) void fn_00645cec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x18u));  /* 00645cec MOV ECX,dword ptr [ECX + 0x18] */
    c->r[1] = shr32_f(c, c->r[1], 0x6u);  /* 00645cef SHR ECX,0x6 */
    {   /* 00645cf2 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645cf5u; recomp_jump(c, 0x645d37u); return; }  /* 00645cf5 JE 0x645d37 */
    c->eip = 0x645cf5u; recomp_jump(c, 0x645cf7u); return;
}
__attribute__((noinline)) void fn_00645cf7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645cf7 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00645cfa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645cfcu; recomp_jump(c, 0x645d37u); return; }  /* 00645cfc JE 0x645d37 */
    c->eip = 0x645cfcu; recomp_jump(c, 0x645cfeu); return;
}
__attribute__((noinline)) void fn_00645cfe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00645cfe MOV EAX,dword ptr [ESI + 0x8] */
    c->r[2] = c->r[0];  /* 00645d01 MOV EDX,EAX */
    c->r[2] = shr32_f(c, c->r[2], 0xbu);  /* 00645d03 SHR EDX,0xb */
    {   /* 00645d06 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x645d09u; recomp_jump(c, 0x645d12u); return; }  /* 00645d09 JNE 0x645d12 */
    c->eip = 0x645d09u; recomp_jump(c, 0x645d0bu); return;
}
__attribute__((noinline)) void fn_00645d0b(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 00645d0b SHR EAX,0x5 */
    {   /* 00645d0e TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645d10u; recomp_jump(c, 0x645d37u); return; }  /* 00645d10 JE 0x645d37 */
    c->eip = 0x645d10u; recomp_jump(c, 0x645d12u); return;
}
__attribute__((noinline)) void fn_00645d12(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00645d12 MOV EAX,dword ptr [ECX] */
    {   /* 00645d14 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x645d17u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645d14u; recomp_jump(c, 0x645d17u); return;
}
__attribute__((noinline)) void fn_00645d17(X86 *RECOMP_CTX c) {
    {   /* 00645d17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645d18 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 00645d19 MOV ECX,0xae4c60 */
    {   /* 00645d1e CALL 0x65ed20 */
        c->r[4] -= 4; wr32(c->r[4], 0x645d23u);
        recomp_call(c, 0x65ed20u);
    }
    c->eip = 0x645d1eu; recomp_jump(c, 0x645d23u); return;
}
__attribute__((noinline)) void fn_00645d23(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645d23 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00645d26 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645d28u; recomp_jump(c, 0x645d30u); return; }  /* 00645d28 JE 0x645d30 */
    c->eip = 0x645d28u; recomp_jump(c, 0x645d2au); return;
}
__attribute__((noinline)) void fn_00645d2a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00645d2a MOV EDX,dword ptr [ECX] */
    {   /* 00645d2c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645d2e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x645d30u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645d2eu; recomp_jump(c, 0x645d30u); return;
}
__attribute__((noinline)) void fn_00645d30(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x58u), (uint32_t)(0x0u));  /* 00645d30 MOV dword ptr [ESI + 0x58],0x0 */
    c->eip = 0x645d30u; recomp_jump(c, 0x645d37u); return;
}
__attribute__((noinline)) void fn_00645d37(X86 *RECOMP_CTX c) {
    {   /* 00645d37 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00645d38 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00645d39 RET 0x4 */
}
__attribute__((noinline)) void fn_00645d40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 00645d40 MOV EAX,dword ptr [0xad51a8] */
    {   /* 00645d45 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[0] + 0x20u));  /* 00645d46 MOV EBP,dword ptr [EAX + 0x20] */
    {   /* 00645d49 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645d4a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00645d4c TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00645d4e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00645d4f MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x645d51u; recomp_jump(c, 0x645dbau); return; }  /* 00645d51 JE 0x645dba */
    c->eip = 0x645d51u; recomp_jump(c, 0x645d53u); return;
}
__attribute__((noinline)) void fn_00645d53(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00645d53 MOV EDX,dword ptr [EDI] */
    {   /* 00645d55 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x645d5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645d55u; recomp_jump(c, 0x645d5bu); return;
}
__attribute__((noinline)) void fn_00645d5b(X86 *RECOMP_CTX c) {
    {   /* 00645d5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645d5du; recomp_jump(c, 0x645dbau); return; }  /* 00645d5d JE 0x645dba */
    c->eip = 0x645d5du; recomp_jump(c, 0x645d5fu); return;
}
__attribute__((noinline)) void fn_00645d5f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00645d5f MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00645d63 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 00645d64 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 00645d68 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645d69 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645d6a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645d6b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00645d6c MOV ECX,EBP */
    {   /* 00645d6e CALL 0x695690 */
        c->r[4] -= 4; wr32(c->r[4], 0x645d73u);
        recomp_call(c, 0x695690u);
    }
    c->eip = 0x645d6eu; recomp_jump(c, 0x645d73u); return;
}
__attribute__((noinline)) void fn_00645d73(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00645d73 MOV ESI,EAX */
    {   /* 00645d75 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645d77u; recomp_jump(c, 0x645db1u); return; }  /* 00645d77 JE 0x645db1 */
    c->eip = 0x645d77u; recomp_jump(c, 0x645d79u); return;
}
__attribute__((noinline)) void fn_00645d79(X86 *RECOMP_CTX c) {
    {   /* 00645d79 TEST BL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645d7cu; recomp_jump(c, 0x645da5u); return; }  /* 00645d7c JE 0x645da5 */
    c->eip = 0x645d7cu; recomp_jump(c, 0x645d7eu); return;
}
__attribute__((noinline)) void fn_00645d7e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00645d7e MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 00645d80 MOV ECX,EDI */
    {   /* 00645d82 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x645d88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645d82u; recomp_jump(c, 0x645d88u); return;
}
__attribute__((noinline)) void fn_00645d88(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00645d88 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00645d8a MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00645d8d MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00645d90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645d91 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645d92 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645d93 MOV ECX,ESI */
    {   /* 00645d95 CALL 0x69e050 */
        c->r[4] -= 4; wr32(c->r[4], 0x645d9au);
        recomp_call(c, 0x69e050u);
    }
    c->eip = 0x645d95u; recomp_jump(c, 0x645d9au); return;
}
__attribute__((noinline)) void fn_00645d9a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00645d9a MOV EAX,dword ptr [ESI] */
    {   /* 00645d9c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645d9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00645d9e MOV ECX,EBP */
    {   /* 00645da0 CALL 0x6929e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645da5u);
        recomp_call(c, 0x6929e0u);
    }
    c->eip = 0x645da0u; recomp_jump(c, 0x645da5u); return;
}
__attribute__((noinline)) void fn_00645da5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00645da5 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00645da9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645daa MOV ECX,ESI */
    {   /* 00645dac CALL 0x69de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x645db1u);
        recomp_call(c, 0x69de90u);
    }
    c->eip = 0x645dacu; recomp_jump(c, 0x645db1u); return;
}
__attribute__((noinline)) void fn_00645db1(X86 *RECOMP_CTX c) {
    {   /* 00645db1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00645db2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00645db3 MOV EAX,ESI */
    {   /* 00645db5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00645db6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00645db7 RET 0xc */
}
__attribute__((noinline)) void fn_00645dba(X86 *RECOMP_CTX c) {
    {   /* 00645dba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00645dbb MOV EAX,ESI */
    {   /* 00645dbd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00645dbe POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00645dbf RET 0xc */
}
__attribute__((noinline)) void fn_00645dd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 00645dd0 MOV EAX,dword ptr [0xad51a8] */
    {   /* 00645dd5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[0] + 0x20u));  /* 00645dd6 MOV EBP,dword ptr [EAX + 0x20] */
    {   /* 00645dd9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645dda XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00645ddc TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00645dde PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00645ddf MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x645de1u; recomp_jump(c, 0x645e70u); return; }  /* 00645de1 JE 0x645e70 */
    c->eip = 0x645de1u; recomp_jump(c, 0x645de7u); return;
}
__attribute__((noinline)) void fn_00645de7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00645de7 MOV EDX,dword ptr [EDI] */
    {   /* 00645de9 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x645defu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645de9u; recomp_jump(c, 0x645defu); return;
}
__attribute__((noinline)) void fn_00645def(X86 *RECOMP_CTX c) {
    {   /* 00645def TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645df1u; recomp_jump(c, 0x645e70u); return; }  /* 00645df1 JE 0x645e70 */
    c->eip = 0x645df1u; recomp_jump(c, 0x645df3u); return;
}
__attribute__((noinline)) void fn_00645df3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00645df3 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(0xad76b4u);  /* 00645df7 MOV ECX,dword ptr [0xad76b4] */
    {   /* 00645dfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645dfe CALL 0x4439b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645e03u);
        recomp_call(c, 0x4439b0u);
    }
    c->eip = 0x645dfeu; recomp_jump(c, 0x645e03u); return;
}
__attribute__((noinline)) void fn_00645e03(X86 *RECOMP_CTX c) {
    {   /* 00645e03 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645e05u; recomp_jump(c, 0x645e70u); return; }  /* 00645e05 JE 0x645e70 */
    c->eip = 0x645e05u; recomp_jump(c, 0x645e07u); return;
}
__attribute__((noinline)) void fn_00645e07(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00645e07 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00645e0b MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 00645e0e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 00645e0f MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 00645e13 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645e14 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645e15 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00645e16 MOV ECX,EBP */
    {   /* 00645e18 CALL 0x6953c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645e1du);
        recomp_call(c, 0x6953c0u);
    }
    c->eip = 0x645e18u; recomp_jump(c, 0x645e1du); return;
}
__attribute__((noinline)) void fn_00645e1d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00645e1d MOV ESI,EAX */
    {   /* 00645e1f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645e21u; recomp_jump(c, 0x645e67u); return; }  /* 00645e21 JE 0x645e67 */
    c->eip = 0x645e21u; recomp_jump(c, 0x645e23u); return;
}
__attribute__((noinline)) void fn_00645e23(X86 *RECOMP_CTX c) {
    {   /* 00645e23 TEST BL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645e26u; recomp_jump(c, 0x645e4fu); return; }  /* 00645e26 JE 0x645e4f */
    c->eip = 0x645e26u; recomp_jump(c, 0x645e28u); return;
}
__attribute__((noinline)) void fn_00645e28(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00645e28 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 00645e2a MOV ECX,EDI */
    {   /* 00645e2c CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x645e32u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645e2cu; recomp_jump(c, 0x645e32u); return;
}
__attribute__((noinline)) void fn_00645e32(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00645e32 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00645e34 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00645e37 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00645e3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645e3b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645e3c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645e3d MOV ECX,ESI */
    {   /* 00645e3f CALL 0x69e050 */
        c->r[4] -= 4; wr32(c->r[4], 0x645e44u);
        recomp_call(c, 0x69e050u);
    }
    c->eip = 0x645e3fu; recomp_jump(c, 0x645e44u); return;
}
__attribute__((noinline)) void fn_00645e44(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00645e44 MOV EAX,dword ptr [ESI] */
    {   /* 00645e46 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645e47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00645e48 MOV ECX,EBP */
    {   /* 00645e4a CALL 0x6929e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x645e4fu);
        recomp_call(c, 0x6929e0u);
    }
    c->eip = 0x645e4au; recomp_jump(c, 0x645e4fu); return;
}
__attribute__((noinline)) void fn_00645e4f(X86 *RECOMP_CTX c) {
    {   /* 00645e4f PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645e54 MOV ECX,ESI */
    {   /* 00645e56 CALL 0x69df80 */
        c->r[4] -= 4; wr32(c->r[4], 0x645e5bu);
        recomp_call(c, 0x69df80u);
    }
    c->eip = 0x645e56u; recomp_jump(c, 0x645e5bu); return;
}
__attribute__((noinline)) void fn_00645e5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00645e5b MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00645e5f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00645e60 MOV ECX,ESI */
    {   /* 00645e62 CALL 0x69de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x645e67u);
        recomp_call(c, 0x69de90u);
    }
    c->eip = 0x645e62u; recomp_jump(c, 0x645e67u); return;
}
__attribute__((noinline)) void fn_00645e67(X86 *RECOMP_CTX c) {
    {   /* 00645e67 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00645e68 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00645e69 MOV EAX,ESI */
    {   /* 00645e6b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00645e6c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00645e6d RET 0x10 */
}
__attribute__((noinline)) void fn_00645e70(X86 *RECOMP_CTX c) {
    {   /* 00645e70 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00645e71 MOV EAX,ESI */
    {   /* 00645e73 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00645e74 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00645e75 RET 0x10 */
}
__attribute__((noinline)) void fn_00645e80(X86 *RECOMP_CTX c) {
    {   /* 00645e80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645e81 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00645e82 MOV ESI,ECX */
    {   /* 00645e84 CALL 0x4da580 */
        c->r[4] -= 4; wr32(c->r[4], 0x645e89u);
        recomp_call(c, 0x4da580u);
    }
    c->eip = 0x645e84u; recomp_jump(c, 0x645e89u); return;
}
__attribute__((noinline)) void fn_00645e89(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00645e89 MOV EDI,EAX */
    {   /* 00645e8b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645e8du; recomp_jump(c, 0x645eb2u); return; }  /* 00645e8d JE 0x645eb2 */
    c->eip = 0x645e8du; recomp_jump(c, 0x645e8fu); return;
}
__attribute__((noinline)) void fn_00645e8f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 00645e8f MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 00645e92 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645e94u; recomp_jump(c, 0x645eb2u); return; }  /* 00645e94 JE 0x645eb2 */
    c->eip = 0x645e94u; recomp_jump(c, 0x645e96u); return;
}
__attribute__((noinline)) void fn_00645e96(X86 *RECOMP_CTX c) {
    {   /* 00645e96 PUSH 0xa407b4 */
        uint32_t v_ = 0xa407b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00645e9b MOV ECX,EDI */
    {   /* 00645e9d CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x645ea2u);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x645e9du; recomp_jump(c, 0x645ea2u); return;
}
__attribute__((noinline)) void fn_00645ea2(X86 *RECOMP_CTX c) {
    {   /* 00645ea2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x645ea4u; recomp_jump(c, 0x645eb2u); return; }  /* 00645ea4 JE 0x645eb2 */
    c->eip = 0x645ea4u; recomp_jump(c, 0x645ea6u); return;
}
__attribute__((noinline)) void fn_00645ea6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00645ea6 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 00645ea9 MOV EDX,dword ptr [ECX] */
    {   /* 00645eab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00645eac CALL dword ptr [EDX + 0x46c] */
        uint32_t t_ = rd32((c->r[2] + 0x46cu));
        c->r[4] -= 4; wr32(c->r[4], 0x645eb2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x645eacu; recomp_jump(c, 0x645eb2u); return;
}
bool unit_006458ce(X86* c, uint32_t va) {
    switch (va) {
    case 0x6458ce: fn_006458ce(c); return true;
    case 0x6458dd: fn_006458dd(c); return true;
    case 0x6458e9: fn_006458e9(c); return true;
    case 0x6458ee: fn_006458ee(c); return true;
    case 0x6458fa: fn_006458fa(c); return true;
    case 0x645900: fn_00645900(c); return true;
    case 0x64590a: fn_0064590a(c); return true;
    case 0x645910: fn_00645910(c); return true;
    case 0x645920: fn_00645920(c); return true;
    case 0x64592f: fn_0064592f(c); return true;
    case 0x64593c: fn_0064593c(c); return true;
    case 0x645948: fn_00645948(c); return true;
    case 0x64594a: fn_0064594a(c); return true;
    case 0x645960: fn_00645960(c); return true;
    case 0x645971: fn_00645971(c); return true;
    case 0x645978: fn_00645978(c); return true;
    case 0x64597c: fn_0064597c(c); return true;
    case 0x64598a: fn_0064598a(c); return true;
    case 0x645996: fn_00645996(c); return true;
    case 0x64599d: fn_0064599d(c); return true;
    case 0x6459a9: fn_006459a9(c); return true;
    case 0x6459b0: fn_006459b0(c); return true;
    case 0x6459d9: fn_006459d9(c); return true;
    case 0x6459e8: fn_006459e8(c); return true;
    case 0x6459ef: fn_006459ef(c); return true;
    case 0x6459fa: fn_006459fa(c); return true;
    case 0x6459ff: fn_006459ff(c); return true;
    case 0x645a0b: fn_00645a0b(c); return true;
    case 0x645a12: fn_00645a12(c); return true;
    case 0x645a18: fn_00645a18(c); return true;
    case 0x645a24: fn_00645a24(c); return true;
    case 0x645a2b: fn_00645a2b(c); return true;
    case 0x645a30: fn_00645a30(c); return true;
    case 0x645a38: fn_00645a38(c); return true;
    case 0x645a42: fn_00645a42(c); return true;
    case 0x645a47: fn_00645a47(c); return true;
    case 0x645a51: fn_00645a51(c); return true;
    case 0x645a64: fn_00645a64(c); return true;
    case 0x645a6b: fn_00645a6b(c); return true;
    case 0x645a78: fn_00645a78(c); return true;
    case 0x645a83: fn_00645a83(c); return true;
    case 0x645a8a: fn_00645a8a(c); return true;
    case 0x645a8f: fn_00645a8f(c); return true;
    case 0x645a98: fn_00645a98(c); return true;
    case 0x645aa2: fn_00645aa2(c); return true;
    case 0x645aa7: fn_00645aa7(c); return true;
    case 0x645ab1: fn_00645ab1(c); return true;
    case 0x645ac4: fn_00645ac4(c); return true;
    case 0x645acb: fn_00645acb(c); return true;
    case 0x645ad8: fn_00645ad8(c); return true;
    case 0x645ae4: fn_00645ae4(c); return true;
    case 0x645aeb: fn_00645aeb(c); return true;
    case 0x645af0: fn_00645af0(c); return true;
    case 0x645af9: fn_00645af9(c); return true;
    case 0x645b03: fn_00645b03(c); return true;
    case 0x645b08: fn_00645b08(c); return true;
    case 0x645b12: fn_00645b12(c); return true;
    case 0x645b25: fn_00645b25(c); return true;
    case 0x645b2c: fn_00645b2c(c); return true;
    case 0x645b36: fn_00645b36(c); return true;
    case 0x645b3f: fn_00645b3f(c); return true;
    case 0x645b46: fn_00645b46(c); return true;
    case 0x645b4b: fn_00645b4b(c); return true;
    case 0x645b50: fn_00645b50(c); return true;
    case 0x645b5a: fn_00645b5a(c); return true;
    case 0x645b5c: fn_00645b5c(c); return true;
    case 0x645b66: fn_00645b66(c); return true;
    case 0x645b79: fn_00645b79(c); return true;
    case 0x645b80: fn_00645b80(c); return true;
    case 0x645b82: fn_00645b82(c); return true;
    case 0x645b84: fn_00645b84(c); return true;
    case 0x645b8c: fn_00645b8c(c); return true;
    case 0x645ba2: fn_00645ba2(c); return true;
    case 0x645bac: fn_00645bac(c); return true;
    case 0x645bb0: fn_00645bb0(c); return true;
    case 0x645bb9: fn_00645bb9(c); return true;
    case 0x645bc5: fn_00645bc5(c); return true;
    case 0x645bc9: fn_00645bc9(c); return true;
    case 0x645bd1: fn_00645bd1(c); return true;
    case 0x645bdd: fn_00645bdd(c); return true;
    case 0x645bee: fn_00645bee(c); return true;
    case 0x645bf5: fn_00645bf5(c); return true;
    case 0x645c00: fn_00645c00(c); return true;
    case 0x645c30: fn_00645c30(c); return true;
    case 0x645c44: fn_00645c44(c); return true;
    case 0x645c4b: fn_00645c4b(c); return true;
    case 0x645c58: fn_00645c58(c); return true;
    case 0x645c60: fn_00645c60(c); return true;
    case 0x645c68: fn_00645c68(c); return true;
    case 0x645c75: fn_00645c75(c); return true;
    case 0x645c7c: fn_00645c7c(c); return true;
    case 0x645c88: fn_00645c88(c); return true;
    case 0x645c90: fn_00645c90(c); return true;
    case 0x645ca0: fn_00645ca0(c); return true;
    case 0x645ca5: fn_00645ca5(c); return true;
    case 0x645cac: fn_00645cac(c); return true;
    case 0x645cb5: fn_00645cb5(c); return true;
    case 0x645cbc: fn_00645cbc(c); return true;
    case 0x645cc4: fn_00645cc4(c); return true;
    case 0x645ccb: fn_00645ccb(c); return true;
    case 0x645cd5: fn_00645cd5(c); return true;
    case 0x645ce5: fn_00645ce5(c); return true;
    case 0x645cec: fn_00645cec(c); return true;
    case 0x645cf7: fn_00645cf7(c); return true;
    case 0x645cfe: fn_00645cfe(c); return true;
    case 0x645d0b: fn_00645d0b(c); return true;
    case 0x645d12: fn_00645d12(c); return true;
    case 0x645d17: fn_00645d17(c); return true;
    case 0x645d23: fn_00645d23(c); return true;
    case 0x645d2a: fn_00645d2a(c); return true;
    case 0x645d30: fn_00645d30(c); return true;
    case 0x645d37: fn_00645d37(c); return true;
    case 0x645d40: fn_00645d40(c); return true;
    case 0x645d53: fn_00645d53(c); return true;
    case 0x645d5b: fn_00645d5b(c); return true;
    case 0x645d5f: fn_00645d5f(c); return true;
    case 0x645d73: fn_00645d73(c); return true;
    case 0x645d79: fn_00645d79(c); return true;
    case 0x645d7e: fn_00645d7e(c); return true;
    case 0x645d88: fn_00645d88(c); return true;
    case 0x645d9a: fn_00645d9a(c); return true;
    case 0x645da5: fn_00645da5(c); return true;
    case 0x645db1: fn_00645db1(c); return true;
    case 0x645dba: fn_00645dba(c); return true;
    case 0x645dd0: fn_00645dd0(c); return true;
    case 0x645de7: fn_00645de7(c); return true;
    case 0x645def: fn_00645def(c); return true;
    case 0x645df3: fn_00645df3(c); return true;
    case 0x645e03: fn_00645e03(c); return true;
    case 0x645e07: fn_00645e07(c); return true;
    case 0x645e1d: fn_00645e1d(c); return true;
    case 0x645e23: fn_00645e23(c); return true;
    case 0x645e28: fn_00645e28(c); return true;
    case 0x645e32: fn_00645e32(c); return true;
    case 0x645e44: fn_00645e44(c); return true;
    case 0x645e4f: fn_00645e4f(c); return true;
    case 0x645e5b: fn_00645e5b(c); return true;
    case 0x645e67: fn_00645e67(c); return true;
    case 0x645e70: fn_00645e70(c); return true;
    case 0x645e80: fn_00645e80(c); return true;
    case 0x645e89: fn_00645e89(c); return true;
    case 0x645e8f: fn_00645e8f(c); return true;
    case 0x645e96: fn_00645e96(c); return true;
    case 0x645ea2: fn_00645ea2(c); return true;
    case 0x645ea6: fn_00645ea6(c); return true;
    default: return false;
    }
}
