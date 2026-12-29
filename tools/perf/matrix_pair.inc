// Entry 006ca0ad is charged. Stop before 006ca0ff with both cdecl argument
// lists still live, exactly as after the second 00717120 RET.
template<unsigned Size>
static inline bool matrix_pair(X86 *c, unsigned &left, unsigned &previous) {
    #pragma clang fp contract(off)
    static_assert(Size<=0x40000000u);
    const unsigned s=c->r[4], self=c->r[6], a=c->r[7];
    if (left<5 || c->eip!=0x6ca0ad || g_mem!=arena ||
        (reob_fault|g_watch_len|g_dirty_count|recomp_frame_watch) ||
        c->eflags_df || c->fpu_top || (c->fpu_cw&0xe00u)!=0x200u ||
        s<GUEST_NULL_LIMIT+56 || s>Size-60 ||
        self<GUEST_NULL_LIMIT || self>Size-0x64c ||
        a<GUEST_NULL_LIMIT || a>Size-52) return false;

    const unsigned v=self+0x628;
    if (!(a+52<=s-56 || a>=s+60) || !(v+36<=s-56 || v>=s+60) ||
        !(a+52<=v || a>=v+36)) return false;

    // Bound all inputs before writing anything. Each scaled coefficient
    // rounds to single precision before either vector multiply.
    unsigned high=0;
    auto read=[&](unsigned p) {
        unsigned bits=rd32(p), mag=bits&0x7fffffffu;
        high=mag>high ? mag : high;
        return double(std::bit_cast<float>(bits));
    };
    const double scale=read(a+48);
    double m[9], pair[6];
    #pragma clang loop unroll(full)
    for (unsigned i=0;i<9;i++) m[i]=double(float(scale*read(a+4*i)));
    #pragma clang loop unroll(full)
    for (unsigned i=0;i<6;i++) pair[i]=read(v+4*i);
    if (high>=0x4e800000u) return false;

    // Preserve FADDP order and the unrounded final contents of x87 slots.
    auto dot=[&](unsigned j,unsigned k) {
        return (m[j+6]*pair[k+2]+m[j+3]*pair[k+1])+pair[k]*m[j];
    };
    const double last=pair[3]*m[0];
    const double x=dot(0,3), y=dot(1,3), z=dot(2,3);
    wr32(s-56,a); wr32(s-52,self);
    #pragma clang loop unroll(full)
    for (unsigned i=0;i<9;i++) {
        wrf32(s+24+4*i,float(m[i]));
        if (i<5) wrf32(s-48+4*i,float(m[i]));
    }
    // The last four scratch coefficients and the original 00717040
    // arguments are overwritten by the two later calls.
    wr32(s-28,0x6ca0ff); wr32(s-24,s+12); wr32(s-20,v+12); wr32(s-16,s+24);
    wr32(s-12,s+12); wr32(s-8,v); wr32(s-4,s+24);
    wrf32(v+24,float(dot(0,0))); wrf32(v+28,float(dot(1,0))); wrf32(v+32,float(dot(2,0)));
    wrf32(s+12,float(x)); wrf32(s+16,float(y)); wrf32(s+20,float(z));
    c->st[4]=last; c->st[5]=x; c->st[6]=y; c->st[7]=z;
    for (unsigned i=4;i<8;i++) {
        c->st_bits[i]=0; c->st_exact[i]=0; ftag_put(c,i,FTAG_EMPTY);
    }
    c->r[0]=s+12; c->r[1]=s+24; c->r[2]=v+12; c->r[4]=s-24;
    // The final integer flags are still those of ADD ESP,36 at 007170ba.
    c->eflags_cf=c->eflags_of=c->eflags_zf=c->eflags_sf=0;
    c->eflags_af=((s-48)^(s-12))>>4&1;
    c->eflags_pf=parity8(s-12);
    c->eip=0x6ca0ff;
    previous=0x717120;
    left-=5;
    return true;
}
