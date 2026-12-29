
// The driver already charged 7230. No shared memory or observers: every
// 6dff70 write on the accepted path stores exactly the value it read.
static bool state_parent(X86* c,uint32_t& left,uint32_t& prev) {
    const unsigned sp=c->r[4],object=c->r[1];
    if (left<84 || sp<GUEST_NULL_LIMIT+80 || sp>GUEST_SIZE || g_mem!=arena ||
        (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault)) return false;
    auto safe=[sp](unsigned a,unsigned n) {
        return a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-n && (a>=sp || a+n<=sp-80);
    };
    // 8220 reads the slot limit. Both 7ed0 and ff70 must short-circuit
    // for key 11. Exclude the complete global range from the scratch stack.
    if (!safe(object,16) || !safe(0xaced38,0xae71d8-0xaced38)) return false;
    const unsigned slot=rd32(object),base=rd32(object+12),ax=rd16(0xae7196);
    if (slot>0xffff || slot>=rd32(0xaced38) || ax<8 || !safe(base,0xa9)) return false;
    const unsigned self=rd32(0xae71d4),last=rd32(0xae70f8);
    if (!safe(self,4) || !safe(last,4)) return false;
    const unsigned vt=rd32(self),last_vt=rd32(last);
    if (!safe(vt,0xd4) || !safe(last_vt,0xcc) || rd32(vt+0xc8)!=0x6dff70 ||
        rd32(vt+0xd0)!=0x6e03f0 || rd32(last_vt+0xc8)!=0x6dff70) return false;

    // 20 more wrapper/lookup blocks + 8*3 + 5*8. Each active first-pass
    // lane adds the virtual CALL and five equal-value blocks.
    unsigned cost=84;
    const unsigned eight=self+0x920+64*slot,five=self+0xd20+40*slot;
    if (!safe(eight,64) || !safe(five,40)) return false;
    for (unsigned i=0;i<8;++i) {
        if (!rd8(base+0x5c+i)) {
            if (rd8(base+0x2c+i)) return false;
            continue;
        }
        const unsigned table=0xae7180+2*rd16(0xae71c4+2*i);
        if (!safe(table,2)) return false;
        const unsigned index=rd16(table);
        if (index>=8 || rd32(eight+8*index)!=rd32(base+0x3c+4*i)) return false;
        cost+=6;
    }
    if (left<cost) return false;
    unsigned key=0,value=0;
    for (unsigned i=0;i<5;++i) {
        if (!rd8(base+0xa4+i)) return false;
        key=rd32(0xae716c+4*i);
        if (key>0xffff) return false;
        const unsigned table=0xae7150+2*key;
        if (!safe(table,2)) return false;
        const unsigned index=rd16(table);
        value=rd32(base+0x90+4*i);
        if (index>=5 || rd32(five+8*index)!=value) return false;
    }

    // Pass two overwrites all first-pass pushes. 7010 zeroes byte sp-18
    // of the saved object and overwrites sp-52 through sp-24.
    auto put=[sp](unsigned depth,unsigned v) { memcpy(arena+sp-depth,&v,4); };
    put(4,c->r[6]); put(8,0x6d724d); put(12,0x6d723e); put(16,0);
    put(20,object&0xff00ffffu); put(24,object); put(28,c->r[7]); put(32,0);
    put(36,slot); put(40,11); put(44,slot); put(48,0x6d7058);
    put(52,c->r[3]); put(56,value); put(60,key); put(64,slot);
    put(68,0x6d8197); put(72,base+0x7c); put(76,slot); put(80,4);

    c->r[0]=ax; c->r[1]=last; c->r[2]=last_vt;
    c->r[4]=sp-28; c->r[6]=object;
    const unsigned r=ax-8; // CMP AX,8, unsigned AX >= 8
    c->eflags_cf=0;
    c->eflags_of=((ax^8)&(ax^r))>>15;
    c->eflags_af=((ax^8^r)>>4)&1;
    c->eflags_zf=r==0;
    c->eflags_sf=r>>15;
    c->eflags_pf=parity8(r);
    c->eip=0x6d7058;
    prev=0x6dffc3;
    left-=cost;
    return true;
}
