// All data live in the private helper. Never allocate a table or a stack in
// shared linear memory. The observed head is sampled after the lock mirror.
static volatile U GLOBAL prevObject,prevKey;
#define EACH(X) X(0) X(1) X(2) X(3) X(4) X(5) X(6) X(7) X(8) X(9) X(10) X(11) X(12) X(13)
#define CALLERS(X) EACH(X) X(14) X(15) X(16) X(17) X(18) X(19) X(20) X(21) X(22) X(23) X(24) X(25) X(26) X(27) X(28) X(29) X(30) X(31)
#define BUCKET(n) static volatile Counter GLOBAL bucket##n;
#define CALLER(n) static volatile Counter GLOBAL caller##n;
EACH(BUCKET)
CALLERS(CALLER)
// Prevent LLVM merging conditional accesses into an indirect Wasm global.
EXPOSE(lookupCount) Counter lookupCount(U i) {
#define LOAD_COUNT(n) Counter count##n=bucket##n;
    EACH(LOAD_COUNT)
#define GET(n) if (i==n) return count##n;
    EACH(GET)
    return 0;
}
EXPOSE(lookupCaller) Counter lookupCaller(U i) {
#define LOAD_CALLER(n) Counter result##n=caller##n;
    CALLERS(LOAD_CALLER)
#define READ_CALLER(n) if (i==n) return result##n;
    CALLERS(READ_CALLER)
    return 0;
}
EXPOSE(lookupReset) void lookupReset(void) {
#define ZERO(n) bucket##n=0;
#define EMPTY(n) caller##n=0;
    EACH(ZERO)
    CALLERS(EMPTY)
    prevObject=prevKey=0;
}
#define ASSIGN(n) static __attribute__((noinline)) void assign##n(Counter v) { caller##n=v; }
CALLERS(ASSIGN)
static __attribute__((noinline)) void remember(U caller) {
#define RECORD(n) { Counter v=caller##n; if (!v || (U)v==caller) { \
    assign##n((v ? v : caller)+(1ull<<32)); return; } }
    CALLERS(RECORD)
    bucket9++;
}
static inline U valid_span(U p,U n) {
    return p>=65536 && n<=bytes && p<=bytes-n;
}
// sp refers to the entry stack, not the post-stdcall ESP. Record only
// relative frequencies and executable return PCs, never object pointers.
static __attribute__((noinline)) void invalid_lookup(void) { bucket1++; }
static void inspect_lookup(U entry) {
    bucket0++;
    U obj=load(regs+12),cache=load(regs+24),key=load(regs+28);
    if (!valid_span(entry,29) || !valid_span(obj,8) || !valid_span(cache,16) ||
        load(regs+20) || key>=96 || *(unsigned char*)(guest+entry+28)!=key) {
        invalid_lookup(); return;
    }
    U caller=load(guest+entry+24);
    if (caller-base>=length) { invalid_lookup(); return; }
    remember(caller);
    U changed=load(guest+cache+12)!=obj;
    bucket2+=changed; bucket3+=!changed;
    if (prevObject==obj && prevKey==key) bucket4++;
    if (prevObject==obj) bucket10++;
    if (key>=93) bucket11++;
    prevObject=obj;
    prevKey=key;
    U node=load(guest+obj+4),visits=0;
    while (node && visits<64 && valid_span(node,12)) {
        visits++;
        if (*(unsigned char*)(guest+node+4)==key) {
            bucket5++;
            bucket8+=visits;
            if (changed) bucket12++;
            if (visits==1) bucket13++;
            return;
        }
        node=load(guest+node+8);
    }
    bucket8+=visits;
    bucket7+=!!node; bucket6+=!node;
}
