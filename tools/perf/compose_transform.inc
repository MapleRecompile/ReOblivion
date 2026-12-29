// Compose two NiTransform records, retaining all three guest matrix copies.
// The caller has charged 00532410. No side effects until every guard passes.
template<unsigned Size>
static inline bool compose_transform(X86 *c, unsigned &left, unsigned &prev) {
    #pragma clang fp contract(off)
    static_assert(Size<=0x40000000u);
    const unsigned sp=c->r[4], base=sp-128, a=c->r[1];
    if (left<4 || g_mem!=arena || reob_fault || g_watch_len || g_dirty_count || recomp_frame_watch ||
        c->eflags_df || c->fpu_top || (c->fpu_cw&0xe00u)!=0x200u ||
        sp<GUEST_NULL_LIMIT+184 || sp>Size-12) return false;
    const unsigned b=rd32(sp+8), out=rd32(sp+4);
    auto safe=[&](unsigned p) {
        return p>=GUEST_NULL_LIMIT && p<=Size-52 && (p+52<=base-56 || p>=sp+12);
    };
    if (!safe(a) || !safe(b) || !safe(out)) return false;

    // Finite magnitudes below 2^30 keep every float narrowing finite,
    // including the scaled sum of three products. The inputs can alias.
    double l[13],r[13];
    unsigned high=0;
    #pragma clang loop unroll(full)
    for (unsigned i=0; i<13; ++i) {
        unsigned x=rd32(a+4*i), y=rd32(b+4*i);
        unsigned ax=x&0x7fffffffu, ay=y&0x7fffffffu;
        high=high<ax ? ax : high;
        high=high<ay ? ay : high;
        l[i]=std::bit_cast<float>(x);
        r[i]=std::bit_cast<float>(y);
    }
    if (high>=0x4e800000u) return false;

    // The order of the three terms differs by element in 00716f30.
    // Each rounded value also survives at the two caller temporaries.
    auto element=[&](unsigned i,unsigned j,unsigned k,unsigned m,unsigned n) {
        const float value=float((l[3*i+k]*r[3*k+j]+l[3*i+m]*r[3*m+j])+l[3*i+n]*r[3*n+j]);
        unsigned d=4*(3*i+j);
        wrf32(base-48+d,value);
        wrf32(base+40+d,value);
        wrf32(base+76+d,value);
        wrf32(out+d,value);
    };
    element(0,0,1,0,2); element(0,1,2,0,1); element(0,2,2,0,1);
    element(1,0,2,1,0); element(1,1,2,1,0); element(1,2,2,1,0);
    element(2,0,2,0,1); element(2,1,0,2,1); element(2,2,0,2,1);

    // 007170c0 rounds before scaling. 00532455 rounds y and z again
    // before translation, while x keeps the unrounded product.
    const double last=l[0]*r[9];
    const float x=float((l[2]*r[11]+l[1]*r[10])+last);
    const float y=float((l[5]*r[11]+l[3]*r[9])+l[4]*r[10]);
    const float z=float((l[8]*r[11]+l[6]*r[9])+l[7]*r[10]);
    const double sy=l[12]*y, sz=l[12]*z, tz=double(float(sz))+l[11];
    const float tx=float(l[12]*x+l[9]), ty=float(double(float(sy))+l[10]);
    const float scale=float(l[12]*r[12]);
    wr32(base-56,c->r[7]); wr32(base-52,c->r[6]);
    wr32(base-12,0x532455u); wr32(base-8,base+16); wr32(base-4,b+36);
    wr32(base,c->r[7]); wr32(base+4,c->r[6]);
    wr32(base+8,c->r[5]); wr32(base+12,c->r[3]);
    wrf32(base+16,tx); wrf32(base+20,ty); wrf32(base+24,float(tz));
    wrf32(base+32,float(sy)); wrf32(base+36,float(sz));
    auto finish=[&](unsigned p) {
        wrf32(p,tx); wrf32(p+4,ty); wrf32(p+8,float(tz)); wrf32(p+12,scale);
    }; finish(base+112); finish(out+36);
    // Restore the values of the popped physical slots, even when empty.
    c->st[4]=last; c->st[5]=sy; c->st[6]=sz; c->st[7]=tz;
    for (unsigned i=4; i<8; ++i) {
        c->st_bits[i]=0; c->st_exact[i]=0; ftag_put(c,i,FTAG_EMPTY);
    }
    c->r[0]=out; c->r[1]=0; c->r[2]=std::bit_cast<unsigned>(tx);
    c->r[4]=sp+12;
    c->eflags_cf=c->eflags_of=c->eflags_af=c->eflags_zf=c->eflags_sf=0;
    c->eflags_pf=parity8(sp);
    c->eip=rd32(sp);
    left-=4;
    prev=0x532455;
    return true;
}
