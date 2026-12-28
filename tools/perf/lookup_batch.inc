// Complete one unobserved pass over the eight/five lane lookup loop.
// 'budget' includes the first block. A miss must not modify even scratch RAM.
// Assumes single-threaded guest execution, as in the unshared test Wasm.
template<bool Five>
static inline bool lookup_batch(X86 *c, unsigned& budget, unsigned& previous) {
    constexpr unsigned n=Five ? 5 : 8;
    constexpr unsigned ret=Five ? 0x6d8197 : 0x6d8132;
    if (c->eip!=(Five ? 0x6d8160 : 0x6d8100) || c->r[6] || budget<3*n ||
        (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) || g_mem!=arena) return false;
    const unsigned sp=c->r[4], base=c->r[5], values=c->r[7], slot=c->r[3];
    static_assert(sizeof(arena)>=0xb10000);
    if (sp<GUEST_NULL_LIMIT+32 || sp>sizeof(arena) || slot>0xffff) return false;
    // No read, including a later lane's read, may see an earlier PUSH.
    auto safe=[sp](unsigned p,unsigned size) {
        return p>=GUEST_NULL_LIMIT && p<=sizeof(arena)-size && (p>=sp || p+size<=sp-32);
    };
    if (!safe(base,0xb0) || !safe(values,0x50) || !safe(0xae7150,0x88)) return false;
    const unsigned self=rd32(0xae71d4);
    if (!safe(self,4)) return false;
    const unsigned vt=rd32(self);
    if (!safe(vt,0xd4) || rd32(vt+(Five ? 0xd0 : 0xc8))!=(Five ? 0x6e03f0 : 0x6dff70)) return false;
    unsigned cost=3*n, last=n, value=0, key=0, address=0;
    for (unsigned i=0;i<n;i++) {
        const bool primary=rd8(base+(Five ? 0xa4 : 0x5c)+i);
        // Secondary-only paths leave the hot set. Skip only when both flags are clear.
        if (!primary) {
            if (Five) return false; // 0x6d8170 leaves the hot switch.
            if (rd8(base+(Five ? 0x80 : 0x2c)+i)) return false;
            continue;
        }
        key=Five ? rd32(0xae716c+i*4) : rd16(0xae71c4+i*2);
        if (key>0xffff) return false;
        const unsigned table=(Five ? 0xae7150 : 0xae7180)+2*key;
        if (!safe(table,2)) return false;
        const unsigned index=rd16(table);
        if (index>=n) return false;
        const unsigned delta=(Five ? 0xd20 : 0x920) + 8*(n*slot+index);
        if (self>sizeof(arena)-delta) return false;
        address=self+delta;
        value=rd32(values+(Five ? 0x24 : 0x30)+4*i);
        // The eight-lane callee writes back exactly the four bytes it read.
        // A changed value would invoke another virtual method. Bail before committing.
        if (!safe(address,4) || rd32(address)!=value) return false;
        last=i;
        cost+=Five ? 5 : 6;
    }
    if (last==n || budget<cost) return false;
    // All active lanes reuse and overwrite the same 32 bytes, no other
    // guest bytes change. The final skipped lane(s) write AL=0 only.
    wr32(sp-4,0);
    wr32(sp-8,value);
    wr32(sp-12,key);
    wr32(sp-16,slot);
    wr32(sp-20,ret);
    wr32(sp-24,Five ? values+4*last : slot);
    wr32(sp-28,Five ? slot : last);
    wr32(sp-32,Five ? last : values+4*last);
    c->r[0]=Five ? address : value&~255u;
    c->r[1]=self;
    c->r[2]=Five ? value : slot;
    c->r[6]=n;
    c->r[7]=values+4*n;
    c->eflags_cf=c->eflags_af=c->eflags_of=c->eflags_sf=0;
    c->eflags_zf=c->eflags_pf=1;
    c->eip=Five ? 0x6d81a0 : 0x6d813b;
    previous=ret;
    budget-=cost;
    return true;
}
