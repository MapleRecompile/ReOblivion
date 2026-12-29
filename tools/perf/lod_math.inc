// L_004990b4 has already been charged. No guest store until the clamp
// decision, so an exhausted budget can still replay the entire path.
static inline bool lod_math(X86* c, uint32_t& left) {
    const unsigned a=c->r[0], b=c->r[6], sp=c->r[4];
    if (left<4 || g_mem!=arena || (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault)
        || c->fpu_top>7 || a<GUEST_NULL_LIMIT || a>GUEST_SIZE-0x278u
        || b<GUEST_NULL_LIMIT || b>GUEST_SIZE-0x291u
        || sp<GUEST_NULL_LIMIT || sp>GUEST_SIZE-0x34u) return false;
    // Earlier stack stores would be visible to later object/constant reads.
    if ((sp+12u<a+0x278u && sp+52u>a+0x170u) ||
        (sp+12u<b+0x291u && sp+52u>b+0x114u) ||
        (sp+12u<0xad9bd0u && sp+52u>0xa60f94u)) return false;
    const unsigned kind=rd8(b+0x290u)-2u;
    if (kind<=5) return false;

    // Paired FLD/FMUL can preserve a quiet NaN payload. Exclude NaNs
    // from the denominator and squared deltas before folding those pairs.
    const unsigned l=rd32(0xad9bccu), r=rd32(0xab3688u);
    if ((l&0x7fffffffu)>0x7f800000u || (r&0x7fffffffu)>0x7f800000u) return false;
    const auto sw=c->fpu_sw;
    const float z=fto_float(c,fx87(c,double(rdf32(b+0x178u))-rdf32(a+0x178u)));
    const float y=fto_float(c,fx87(c,double(rdf32(b+0x174u))-rdf32(a+0x174u)));
    const float x=fto_float(c,fx87(c,double(rdf32(b+0x170u))-rdf32(a+0x170u)));
    if (z!=z || y!=y || x!=x) { c->fpu_sw=sw; return false; }
    const unsigned num=rd32(a+0x274u), radius=rd32(b+0x114u);
    const double den=fx87(c,double(std::bit_cast<float>(l))*std::bit_cast<float>(r));
    const double scale=fx87(c,fdivz(c,std::bit_cast<float>(num),den));
    const double xx=fx87(c,double(x)*x);
    const double yy=fx87(c,double(y)*y);
    const double xy=fx87(c,xx+yy);
    const double zz=fx87(c,double(z)*z);
    const double norm=fx87(c,sqrt(fx87(c,xy+zz)));
    double d=fx87(c,norm-std::bit_cast<float>(radius));
    const double floor=double(rdf32(0xa60f94u));
    // TEST AH,5 / JP skips 49919e for equal, greater and unordered.
    fcom(c,d,floor);
    const bool clamp=d<floor;
    if (clamp && left==4) { c->fpu_sw=sw; return false; }
    if (clamp) d=floor;
    left-=4u+clamp;
    const double square=fx87(c,d*d);
    const double scaled=fx87(c,square*scale);
    const double result=fx87(c,scaled*scale);
    const float stored=fto_float(c,result);
    wrf32(sp+16u,z);
    wrf32(sp+20u,x);
    wr32(sp+48u,0x3f800000u);
    wrf32(sp+12u,stored);
    fcom(c,stored,rdf32(b+0x288u));

    // Popped registers are still observable, including their stale values.
    const unsigned i=(c->fpu_top+7u)&7u, j=(i+7u)&7u, k=(j+7u)&7u;
    c->st[i]=stored;
    c->st[j]=d;
    c->st[k]=result;
    c->st_bits[i]=c->st_bits[j]=c->st_bits[k]=0;
    c->st_exact[i]=c->st_exact[j]=c->st_exact[k]=0;
    c->fpu_tag|=(3u<<(2*i))|(3u<<(2*j))|(3u<<(2*k));
    c->r[0]=(kind&0xffff0000u)|fstsw(c);
    c->r[1]=num;
    c->r[2]=radius;
    // Both TEST instructions preserve AF from CMP EAX,5.
    c->eflags_af=(kind&15u)<5u;
    const unsigned bits=(c->r[0]>>8)&0x41u;
    c->eflags_zf=!bits;
    c->eflags_sf=c->eflags_cf=c->eflags_of=0;
    c->eflags_pf=parity8(bits);
    c->eip=bits?0x4991edu:0x4991cfu;
    return true;
}
