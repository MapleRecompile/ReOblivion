// Experiment on the six sphere/plane tests. The original 7088f0 entry
// already consumed one block. The two successors of 70895f stay external.
static inline bool plane_scan(X86* c, uint32_t& left, uint32_t& previous) {
    if (left<3 || c->r[1] || c->fpu_top || c->fpu_cw!=0x23f || reob_fault ||
        g_watch_len || g_dirty_count || recomp_frame_watch) return false;
    const auto owner=c->r[6], sphere=c->r[3], p=c->r[7];
    if (owner<65536 || owner>sizeof(arena)-0x90 ||
        sphere<65536 || sphere>sizeof(arena)-0x118 ||
        p<65540 || p>sizeof(arena)-92) return false;
    const auto maskAddr=owner+0x8c;
    // Defer mask writes only for private, unobserved guest memory and
    // only if later loads cannot read the modified bytes.
    if ((maskAddr+4>sphere+0x108 && maskAddr<sphere+0x118) ||
        (maskAddr+4>p-4 && maskAddr<p+92)) return false;
    const auto initial=rd32(maskAddr);
    const double x=rdf32(sphere+0x108), y=rdf32(sphere+0x10c);
    const double z=rdf32(sphere+0x110), radius=rdf32(sphere+0x114);
    if (!__builtin_isfinite(radius)) return false;
    uint32_t i=0, bit=0, mask=initial, ax=0;
    // The 95b/95d bridge and final 95f comparison consume two blocks.
    uint32_t used=2;
    double distance=0;
    bool tested=false, statusInAx=false;
    for (; i<6; ++i) {
        ++used; // 88f0
        ax=mask;
        bit=1u<<i;
        statusInAx=false;
        if (mask & bit) {
            ++used; // 8901
            const auto a=p+16*i;
            // Original binary64 operation order. Binary32 operands cannot
            // overflow a double here. A NaN or infinity anywhere in this
            // arithmetic also gives a non-finite final result.
            const double zx=double(rdf32(a+4))*z + double(rdf32(a-4))*x;
            distance=(zx + y*double(rdf32(a))) - double(rdf32(a+8));
            if (!__builtin_isfinite(distance)) return false;
            tested=statusInAx=true;
            if (distance<=-radius) break; // includes equality (JNP)
            ++used; // 8935
            if (distance>=radius) {
                ++used; // 8942
                bit=~bit;
                mask&=bit;
                ax=mask;
                statusInAx=false;
            }
        }
        ++used; // 8952
    }
    if (used-1>left) return false;
    if (tested) {
        // Every active plane replaces the same three physical slots, leaves
        // them empty, and replaces all FCOM condition bits. No exceptions
        // are possible for finite binary32 inputs with the selected CW.
        c->st[7]=c->st[5]=distance;
        c->st[6]=-radius;
        c->st_exact[7]=c->st_exact[6]=c->st_exact[5]=0;
        c->st_bits[7]=c->st_bits[6]=c->st_bits[5]=0;
        c->fpu_tag|=0xfc00;
        fcom(c,distance,i<6?-radius:radius);
        // FNSTSW executes before the last FSTP on the rejected path.
        if (statusInAx) ax=(ax&0xffff0000u)|fstsw(c)|(i<6?0x3800u:0u);
    }
    if (mask!=initial) wr32(maskAddr,mask);
    c->r[0]=ax;c->r[1]=i;c->r[2]=bit;c->r[7]=p+16*i;
    hot_0070895f(c);
    left-=used-1;
    previous=0x70895f;
    return true;
}
