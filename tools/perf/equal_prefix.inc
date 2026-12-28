#ifdef REOB_STRING_COUNTS
static uint32_t prefix_bins[2][18];
extern "C" uint32_t* prefix_counts() { return &prefix_bins[0][0]; }
#endif

// The current block is already charged. Skip only complete 8-block
// backedges. The next real head restores EAX (or AX) and all six CMP flags.
template<bool Bytes>
static inline void equal_prefix(X86* c,uint32_t& left) {
#ifdef REOB_STRING_COUNTS
    uint32_t* row=prefix_bins[Bytes ? 1 : 0];
    if (left<8 || reob_fault) { ++row[0]; return; }
    const uint32_t before=left;
#else
    if (left<8 || reob_fault) return;
#endif
    uint32_t a=c->r[Bytes ? 6 : 2], b=c->r[Bytes ? 7 : 1];
    while (left>=8 && walk_range(a,Bytes ? 5 : 8) && walk_range(b,5)) {
        const uint32_t x=rd32(a);
        if (x!=rd32(b) || ((x-0x01010101u)&~x&0x80808080u)) break;
        left-=8;
        a+=4;
        b+=4;
    }
#ifdef REOB_STRING_COUNTS
    const uint32_t n=(before-left)/8;
    ++row[n>16 ? 16 : n];
    row[17]+=n;
#endif
    c->r[Bytes ? 6 : 2]=a;
    c->r[Bytes ? 7 : 1]=b;
}
