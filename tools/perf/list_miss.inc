// Each iteration consumes CMP/JE at 00467c50 and MOV/MOV/TEST/JNE at
// 00467c54. The dispatcher has already charged the initial comparison.
// An incomplete iteration is left for the original two translated blocks.
static __attribute__((always_inline)) inline bool list_miss(X86* c, unsigned& left, unsigned& prev) {
    if (!left) return false;
    const unsigned key=c->r[7];
    unsigned node=c->r[0],last=0,value=0,charge=1;
    do {
        if (node<GUEST_NULL_LIMIT || node>GUEST_SIZE-8) break;
        const unsigned item=rd32(node);
        if (item==key) break;
        value=item;
        last=node;
        node=rd32(node+4);
        left-=charge;
        charge=2;
    } while (node && left>=2);
    if (!last) return false;
    c->r[2]=last;
    c->r[0]=node;
    // The generated TEST leaves AF from the preceding CMP untouched.
    c->eflags_af=((value ^ key ^ (value-key))>>4)&1;
    c->eflags_cf=c->eflags_of=0;
    c->eflags_zf=node==0;
    c->eflags_sf=node>>31;
    c->eflags_pf=parity8(node);
    c->eip=node ? 0x467c50u : 0x467c5du;
    prev=0x467c54u;
    return true;
}
