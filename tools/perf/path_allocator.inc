// Only emit categories and byte counts. No stack, object, pool or parent VA
// enters the histogram, including on an invalid or unrecognised call.
#define DECL_HEAP(i) static volatile Counter GLOBAL heap##i; \
    static __attribute__((noinline)) void save_heap##i(Counter n) { heap##i=n; }
SOURCES(DECL_HEAP)
static volatile Counter GLOBAL alloc_total,free_total;
EXPOSE(heapTotal) Counter heapTotal(U freeing) {
    Counter a=alloc_total,b=free_total;
    return freeing ? b : a;
}
EXPOSE(heapRow) Counter heapRow(U index) {
#define HEAP_LOAD(i) Counter value##i=heap##i;
    SOURCES(HEAP_LOAD)
#define HEAP_GET(i) if (index==i) return value##i;
    SOURCES(HEAP_GET)
    return 0;
}
EXPOSE(heapReset) void heapReset(void) {
#define HEAP_RESET(i) heap##i=0;
    SOURCES(HEAP_RESET)
    alloc_total=free_total=0;
}

// Size 0 means unavailable. For a release, report the pool stride, never
// infer the caller's original request from the pointer or the pool class.
static inline U heap_key(U freeing,U a) {
    if (bytes<0xad5018u || a<65536 || a>bytes-28 || load(guest+a+4)!=0xad4980u ||
        load(regs+24)!=0xaae940u) return 0;
    U s=guest+a, link=load(s+20), arg=load(s+24), manager=guest+0xaae940u;
    U wrapper=link==(freeing?0x401ed3u:0x401eb1u);
    if (wrapper && a>bytes-(freeing?36u:40u)) return 0;
    U caller=wrapper?load(s+(freeing?28:32)):link;
    if (caller<0x401000 || caller>=0x9e0000) return 0;
    U group=wrapper?1:2, size=0;
    if (!freeing) {
        if (arg!=load(regs+12) || arg<8) return 0;
        if (wrapper) {
            U requested=load(s+36),align=load(manager+4);
            U n=requested<8?8:requested;
            if (load(s+28)!=1 || !align || (align&(align-1)) || n>~0u-(align-1) ||
                ((n+align-1)&~(align-1))!=arg) return 0;
            if (caller==0x5db967) group=3;
            if (caller==0x674b15) group=4;
            if (caller==0x6744b4) group=5;
            if (caller==0x50ee3c) group=6;
            if (group>=3 && requested!=(group==4?12u:8u)) return 0;
        }
        size=arg>512?513:arg;
    } else {
        if (!arg || arg!=load(regs+28) || (wrapper && load(s+32)!=arg)) return 0;
        if (wrapper) {
            if (caller==0x5dba14) group=7;
            if (caller==0x674bfe) group=8;
            if (caller==0x6734bf) group=9;
        }
        if (!(load(regs+12)&255) && !(*(unsigned char*)(manager+0x170))) {
            U pool=load(guest+0xad4c18u+4*(arg>>24));
            if (pool>=65536 && pool<=bytes-0x114) {
                U p=guest+pool, start=load(p+0x40), span=load(p+0x110), stride=load(p+0x100);
                if (start>=65536 && start<=bytes && span<=bytes-start && stride>=8 && stride<=512 &&
                    span>=stride && arg-start<=span-stride && ((arg-start)&4095u)%stride==0)
                    size=stride;
            }
        }
    }
    return (group<<10)|size;
}

static __attribute__((noinline)) void record_heap(U freeing,U a,U js) {
    Counter inc=1ull<<(js?32:0);
    if (freeing) free_total+=inc;
    else alloc_total+=inc;
    U key=(freeing<<14)|heap_key(freeing,a),shift=js?40:16;
#define HEAP_TRY(i) { Counter v=heap##i; if (!v || (v&65535)==key) { \
    if (((v>>shift)&0xffffff)==0xffffff) return; \
    save_heap##i((v|key)+(1ull<<shift)); return; } }
    SOURCES(HEAP_TRY)
}
