// Single-worker, private-memory path. The caller charged 006d7510 already.
// Finish via the original 006d7524 TEST and branch, with that block charged.
template<unsigned Size>
static __attribute__((noinline)) unsigned linked_setter(uint8_t (&storage)[Size],
                                                       X86 *c, unsigned &left) {
    static_assert(Size>=0xae7148u);
    const unsigned sp=c->r[4];
    if (left<4 || c->eip!=0x6d7510u || sp<GUEST_NULL_LIMIT+28 || sp>Size ||
        g_mem!=storage || (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault)) return 0;
    auto safe=[sp](unsigned p,unsigned n) {
        return p>=GUEST_NULL_LIMIT && p<=Size-n && (p>=sp || p+n<=sp-28);
    };
    if (!safe(0xae7144,4)) return 0;
    const unsigned self=rd32(0xae7144);
    if (!safe(self,4) || self>Size-0x124) return 0;
    const unsigned vt=rd32(self);
    if (!safe(vt,0x68) || rd32(vt+0x64)!=0x6dfe40u) return 0;
    unsigned node=c->r[6],last=0,key=0,value=0,n=0;
    // Stop before a changed setter, an unsafe node, or a partial iteration.
    // Bound even a circular list without inventing a guest stop condition.
    const unsigned limit=left>=159 ? 32 : (left+1)/5;
    do {
        if (!safe(node,12)) break;
        const unsigned index=rd32(node);
        if (index>(Size-self-0x124)/8) break;
        const unsigned slot=self+0x120+index*8;
        if (!safe(slot,4)) break;
        const unsigned expected=rd32(node+4);
        if (rd32(slot)!=expected) break;
        last=node; key=index; value=expected;
        node=rd32(node+8);
        ++n;
    } while (node && n<limit);
    if (!n) return 0;

    // The only non-stack store would write an identical value. Recreate
    // the last seven pushes, including the callee's three saved registers.
    wr32(sp-4,0); wr32(sp-8,value); wr32(sp-12,key); wr32(sp-16,0x6d7524);
    wr32(sp-20,c->r[3]); wr32(sp-24,last); wr32(sp-28,c->r[7]);
    c->r[0]=vt&~255u;
    c->r[1]=self;
    c->r[2]=key;
    c->r[6]=last;
    c->eflags_af=0; // CMP of equal words. The final TEST leaves AF unchanged.
    c->eip=0x6d7524;
    left-=5*n-1;
    return n;
}
