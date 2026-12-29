// The dispatcher has charged 006d6fa1. All three RET targets are hot
// guest blocks. The third still goes through the normal dispatcher.
static inline bool return_chain(X86* c, unsigned& left, unsigned& prev) {
    const unsigned sp=c->r[4];
    if (left<2 || sp<GUEST_NULL_LIMIT || sp>GUEST_SIZE-36u ||
        rd32(sp+4)!=0x6d70cdu || rd32(sp+24)!=0x6d724du ||
        rd32(sp+32)!=0x6c46c3u) return false;

    // POP ESI / RET, POP ESI / ADD ESP,12 / RET, MOV AL,1 / POP ESI / RET.
    // Only the last saved ESI survives. All flags come from the ADD.
    const unsigned a=sp+12u, sum=a+12u;
    c->r[6]=rd32(sp+28);
    c->r[4]=sp+36;
    c->r[0]=(c->r[0]&0xffffff00u)|1u;
    c->eflags_cf=sum<a;
    c->eflags_of=((~(a^12u)&(a^sum))>>31)&1u;
    c->eflags_af=((a^12u^sum)>>4)&1u;
    c->eflags_zf=sum==0;
    c->eflags_sf=sum>>31;
    c->eflags_pf=parity8(sum);
    c->eip=0x6c46c3u;
    prev=0x6d724du;
    left-=2;
    return true;
}
