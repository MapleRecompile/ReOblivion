// Private comparison for the two balanced x87 transform entries. Keep the
// ordinary zone for holes, other PCs, non-finite operands and fault paths.
#include "layout.h"
#include "x86.h"
#include <bit>

bool zone_00717000(X86*,uint32_t,uint32_t&,uint32_t&);
static inline bool readable(uint32_t a,uint32_t n) {
    return a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-n;
}

template<bool Column>
static inline bool transform(X86* RECOMP_CTX c) {
    const uint32_t sp=c->r[R_ESP];
    if (g_watch_len || g_dirty_count || recomp_frame_watch || !readable(sp,Column?16:12)) return false;
    const uint32_t m=Column?rd32(sp+12):c->r[R_ECX], v=rd32(sp+8), out=rd32(sp+4);
    if (!readable(m,36) || !readable(v,12) || !readable(out,12)) return false;
    // Load all inputs before writing. The result may overlap either input,
    // the arguments, or even the return PC (read after the last store).
    double a[9],b[3];
    for (unsigned i=0;i<9;i++) {
        uint32_t bits=rd32(m+4*i);
        if ((bits&0x7f800000u)==0x7f800000u) return false;
        a[i]=std::bit_cast<float>(bits);
    }
    for (unsigned i=0;i<3;i++) {
        uint32_t bits=rd32(v+4*i);
        if ((bits&0x7f800000u)==0x7f800000u) return false;
        b[i]=std::bit_cast<float>(bits);
    }
    // Each product and addition observes the original precision and status.
    auto mul=[&](int i,int j){ return fx87(c,a[i]*b[j]); };
    auto add=[&](double x,double y){ return fx87(c,x+y); };
    double z=mul(8,2);
    z=add(z,Column?mul(5,1):mul(6,0));
    z=add(z,Column?mul(2,0):mul(7,1));
    double y=mul(Column?7:5,2);
    y=add(y,Column?mul(4,1):mul(3,0));
    y=add(y,Column?mul(1,0):mul(4,1));
    double x=mul(Column?6:2,2);
    x=add(x,mul(Column?3:1,1));
    const double last=mul(0,0);
    x=add(x,last);
    // Even popped slots remain visible in a CPU snapshot. All four were
    // written as doubles and then emptied, irrespective of initial TOP.
    const double values[]={z,y,x,last};
    for (unsigned i=0;i<4;i++) {
        unsigned slot=(c->fpu_top-1-i)&7u;
        c->st[slot]=values[i];
        c->st_bits[slot]=0;
        c->st_exact[slot]=0;
        ftag_put(c,slot,FTAG_EMPTY);
    }
    c->fpu_top&=7u;
    c->r[R_EAX]=out;
    if (Column) c->r[R_ECX]=m;
    wrf32(out,fto_float(c,x));
    wrf32(out+4,fto_float(c,y));
    wrf32(out+8,fto_float(c,z));
    c->eip=rd32(sp);
    c->r[R_ESP]=sp+(Column?4:12);
    return true;
}

#ifdef REOB_MATRIX_COUNTS
static uint32_t counts[4];
extern "C" uint32_t caller_count(uint32_t i) { return i<4 ? counts[i] : 0; }
#endif

bool prefix_zone_00717000(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {
    if ((va==0x7170c0u && transform<false>(c)) || (va==0x717120u && transform<true>(c))) {
#ifdef REOB_MATRIX_COUNTS
        ++counts[va==0x717120u];
#endif
        prev=va;
        return true;
    }
#ifdef REOB_MATRIX_COUNTS
    if (va==0x7170c0u || va==0x717120u) ++counts[2+(va==0x717120u)];
#endif
    return zone_00717000(c,va,left,prev);
}
