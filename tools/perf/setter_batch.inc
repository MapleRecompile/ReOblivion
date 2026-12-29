// Fast-forward one unchanged run of setters. The loop head is included in
// budget. Nothing is committed until all reads and callbacks are accounted for.
template<bool Tail, unsigned Size>
static inline bool setter_batch(uint8_t (&arena)[Size], X86 *c, unsigned& budget, unsigned& previous) {
    static_assert(Size>=0xae7200);
    constexpr unsigned head=Tail ? 0x6d6552 : 0x6d64f0;
    constexpr unsigned bound=Tail ? 0xaced40 : 0xaced38;
    constexpr unsigned depth=Tail ? 16 : 32;
    const unsigned first=c->r[6], sp=c->r[4];
    if (c->eip!=head || sp<GUEST_NULL_LIMIT+depth || sp>Size ||
        (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) || g_mem!=arena) return false;

    // The guest's own PUSHes must not alias any preflight load, including
    // the next lane's bounds, keys, object or indirect target.
    auto safe=[sp](unsigned p,unsigned bytes) {
        return p>=GUEST_NULL_LIMIT && p<=Size-bytes && (p>=sp || p+bytes<=sp-depth);
    };
    if (!safe(bound,4) || !safe(0xae70f8,4)) return false;
    const unsigned end=rd32(bound), self=rd32(0xae70f8);
    if (first>=end || end>16 || !safe(self,0xfe0)) return false;
    const unsigned vt=rd32(self);
    if (!safe(vt,0xe4) || rd32(vt+0xe0)!=0x6e0080) return false;

    unsigned a=8,b=8,d=8, cost=4;
    if constexpr (!Tail) {
        if (rd32(vt+0xc8)!=0x6dff70 || !safe(0xae7182,0x30)) return false;
        a=rd16(0xae7182);
        b=rd16(0xae7188);
        d=rd16(0xae71b0);
        cost=13+3*((a<8)+(b<8)+(d<8));
    }
    cost*=end-first;
    if (budget<cost) return false;
    for (unsigned i=first;i<end;i++) {
        if (rd32(self+0xfa0+4*i)!=0) return false;
        if constexpr (!Tail) {
            const unsigned row=self+0x920+64*i;
            if ((a<8 && rd32(row+8*a)!=1) || (b<8 && rd32(row+8*b)!=1) ||
                (d<8 && rd32(row+8*d)!=0)) return false;
        }
    }

    // No observer can see the same-value object stores. Preserve all words
    // left behind by the latest writer at each stack depth.
    const unsigned last=end-1;
    wr32(sp-4,0);
    if constexpr (Tail) {
        wr32(sp-8,last);
        wr32(sp-12,0x6d6563);
        wr32(sp-16,last);
        c->r[2]=0;
    } else {
        wr32(sp-8,0);
        wr32(sp-12,24);
        wr32(sp-16,last);
        wr32(sp-20,0x6d6540);
        wr32(sp-24,c->r[3]);
        if (a<8 || b<8 || d<8) {
            wr32(sp-28,last);
            wr32(sp-32,c->r[7]);
        }
        c->r[2]=d<8 ? last : vt;
    }
    c->r[0]=c->r[6]=end;
    c->r[1]=self;
    c->eflags_cf=c->eflags_af=c->eflags_of=c->eflags_sf=0;
    c->eflags_zf=c->eflags_pf=1;
    previous=Tail ? 0x6d6563 : 0x6d6540;
    c->eip=Tail ? 0x6d656d : 0x6d654a;
    budget-=cost;
    return true;
}
