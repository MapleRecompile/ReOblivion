// Called at 452f10 before charging its first block. Only the direct route
// and a first-node hit in ChangesMap are eligible. No speculative writes.
template<unsigned Limit>
static inline bool actor_hit(X86* c, unsigned& left, unsigned& previous) {
    constexpr unsigned table=0x9f62b8u;
    static_assert(Limit>=table+12);
    const unsigned sp=c->r[4],map=c->r[1];
    if (c->eip!=0x452f10u || left<14 || reob_fault || g_mem!=arena ||
        g_watch_len || g_dirty_count || recomp_frame_watch ||
        sp<GUEST_NULL_LIMIT+48 || sp>Limit-12 || rd32(sp)!=0x453c2cu) return false;
    // Save area, virtual call arguments, return PCs and output slot
    // occupy [sp-48,sp+12). Check before reading through any pointer.
    auto separate=[sp](unsigned p,unsigned n) {
        return p>=GUEST_NULL_LIMIT && p<=Limit-n && (p+n<=sp-48 || p>=sp+12);
    };
    const unsigned form=rd32(sp+4);
    if (!separate(form,16) || !separate(map,12) || !separate(table,12) ||
        rd32(map)!=table || rd32(table+4)!=0x552c70u || rd32(table+8)!=0x552c80u)
        return false;
    const unsigned key=rd32(form+12),count=rd32(map+4),base=rd32(map+8);
    if (!count || base<GUEST_NULL_LIMIT || base>Limit-4 || count>(Limit-base)/4) return false;
    const unsigned bucket=base+4*(key%count);
    if (!separate(bucket,4)) return false;
    const unsigned node=rd32(bucket);
    if (!separate(node,12) || rd32(node+4)!=key) return false;
    const unsigned data=rd32(node+8);
    if (!separate(data,8) || rd32(data+4)) return false;

    // Keep even popped stack data visible. The equality call reuses
    // both words of the hash call and pushes one more return address.
    wr32(sp-4,c->r[3]);
    wr32(sp-8,c->r[6]);
    wr32(sp-12,c->r[7]);
    wr32(sp-16,sp+4);
    wr32(sp-20,key);
    wr32(sp-24,0x452f29u);
    wr32(sp-28,key);
    wr32(sp-32,c->r[6]);
    wr32(sp-36,map);
    wr32(sp-40,key);
    wr32(sp-44,key);
    wr32(sp-48,0x6e0f8cu);
    wr32(sp+4,data);
    const unsigned mask=rd32(sp+8),value=rd32(data)|mask;
    wr32(data,value);
    c->r[0]=c->r[1]=data;
    c->r[2]=mask;
    c->r[4]=sp+12;
    c->eflags_cf=c->eflags_of=c->eflags_af=0;
    c->eflags_zf=value==0;
    c->eflags_sf=value>>31;
    c->eflags_pf=parity8(value);
    c->eip=0x453c2cu;
    previous=0x452f79u;
    left-=14;
    return true;
}
