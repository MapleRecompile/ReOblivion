// The driver already charged 00401a67. Finish at the call to 00401020,
// before charging or executing any part of LeaveCriticalSection.
template<unsigned Size>
static __attribute__((noinline)) bool pool_pop(uint8_t (&storage)[Size], X86 *c,
                                               unsigned &left, unsigned &prev) {
    static_assert(Size>0xad4c18);
    const unsigned sp=c->r[4], size=c->r[3];
    if (left<11 || c->eip!=0x401a67 || c->r[6]!=0xaae940 ||
        size-8>12 || (size&3) || sp<GUEST_NULL_LIMIT+52 || sp>Size ||
        g_mem!=storage || (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) ||
        rd8(0xaae940+0x170)) return false;

    // All reads before committing must be safe. Exclude interference with
    // saved registers, the return slot, the pool header and page counters.
    auto safe=[sp](unsigned p,unsigned n) {
        return p>=GUEST_NULL_LIMIT && p<=Size && n<=Size-p &&
               (p>=sp || p+n<=sp-52);
    };
    const unsigned pool=rd32(0xad4a10+size);
    if (!safe(pool,0x118)) return false;
    const unsigned head=rd32(pool+0x44), count=rd32(pool+0x114);
    if (!head || !count || rd32(pool+0x100)!=size) return false;
    const unsigned base=rd32(pool+0x40), span=rd32(pool+0x110);
    if (!safe(base,span) || span<size || !(base>=pool+0x118 || base+span<=pool)) return false;
    auto slot=[=](unsigned p) {
        unsigned offset=p-base;
        return offset<=span-size && (offset&4095)<=4096-size && (offset&4095)%size==0;
    };
    if (!slot(head) || rd32(head)) return false;
    const unsigned next=rd32(head+4);
    if (next && (left<12 || next==head || !slot(next) || rd32(next)!=head)) return false;
    const unsigned pages=rd32(pool+0x108), offset=((head-base)>>12)*2;
    if (!safe(pages,offset+2)) return false;
    const unsigned entry=pages+offset;
    if (!(entry>=pool+0x118 || entry+2<=pool) ||
        !(entry>=base+span || entry+2<=base)) return false;

    // 00402470's saves remain observable below ESP. Its return slot is
    // overwritten by the final CALL. Do not clear the detached node.
    wr32(sp-40,size);
    wr32(sp-44,c->r[5]);
    wr32(sp-48,c->r[6]);
    wr32(sp-52,c->r[7]);
    wr32(pool+0x44,next);
    if (next) wr32(next,0);
    wr32(pool+0x114,count-1);
    wr16(entry,uint16_t(rd16(entry)+1));
    wr32(sp-4,0x401a9e);
    c->r[0]=c->r[7]=head;
    c->r[1]=0xad4980;
    c->r[2]=pages;
    c->r[4]=sp-4;
    // ADD ESP,32 clears AF. TEST EDI,EDI supplies the remaining flags.
    c->eflags_af=c->eflags_cf=c->eflags_of=c->eflags_zf=0;
    c->eflags_sf=head>>31;
    c->eflags_pf=parity8(head);
    c->eip=0x401020;
    prev=0x401a94;
    left-=next ? 12 : 11;
    return true;
}
