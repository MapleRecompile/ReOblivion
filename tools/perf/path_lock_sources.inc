// One row per return site, with separate cache and JS counts. Keep the
// histogram in private Wasm globals. Never allocate in guest memory.
#define SOURCES(X) X(0) X(1) X(2) X(3) X(4) X(5) X(6) X(7) X(8) X(9) X(10) X(11) X(12) X(13) X(14) X(15) X(16) X(17) X(18) X(19) X(20) X(21) X(22) X(23) X(24) X(25) X(26) X(27) X(28) X(29) X(30) X(31)
#define DECLARE_SITE(i) static volatile Counter GLOBAL src##i; \
    static __attribute__((noinline)) void store_src##i(Counter n) { src##i=n; }
SOURCES(DECLARE_SITE)
static volatile U GLOBAL missed_src;
EXPOSE(srcReset) U srcReset(void) {
#define RESET_SITE(i) src##i=0;
    SOURCES(RESET_SITE)
    U n=missed_src;
    missed_src=0;
    return n;
}
EXPOSE(srcRow) Counter srcRow(U index) {
#define LOAD_SITE(i) Counter value##i=src##i;
    SOURCES(LOAD_SITE)
#define GET_SITE(i) if (index==i) return value##i;
    SOURCES(GET_SITE)
    return 0;
}

static __attribute__((noinline)) void record_source(U target,U a,U js) {
    // Split the common queue wrapper only at known parent return PCs.
    if (target==0x497b2a && a<=bytes-12) {
        U caller=load(guest+a+8);
        if (caller==0x66c4c2 || caller==0x66c90c || caller==0x66d46a || caller==0x66ca59)
            target=caller;
    }
    if (target>=0x401000 && target<0x9e0000) {
        U shift=js?44:24;
#define TRY_SITE(i) { Counter v=src##i; if (!v || (v&0xffffff)==target) { \
    if (((v>>shift)&0xfffff)==0xfffff) break; \
    store_src##i((v|target)+(1ull<<shift)); return; } }
        do { SOURCES(TRY_SITE) } while (0);
    }
    missed_src++;
}
EXPOSE(jsSite) void jsSite(U addr) {
    U a=load(regs+16);
    if (a>=65536 && a<=bytes-8 && load(guest+a+4)==addr)
        record_source(load(guest+a),a,1);
    else missed_src++;
}
