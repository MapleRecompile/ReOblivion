// Local benchmark. All entries preserve the same budget and publish the last
// completed CPU snapshot to private Wasm globals before a potentially trapping run.
typedef unsigned U;
enum { NeedsHost=2, BatchComplete=4099 };
typedef unsigned long long Counter;
typedef unsigned __attribute__((aligned(1))) Word;
#define GLOBAL __attribute__((address_space(1)))
#define EXPOSE(x) __attribute__((export_name(#x)))
#define IMPORT(x) __attribute__((import_module("env"), import_name(#x)))
IMPORT(run) U run(U);
IMPORT(charge) void charge(U,U,U,U);
IMPORT(advance) U advance(U,U);
static U GLOBAL guest,bytes,regs,last,stop,base,length,inc,dec,tid,enter,leave,get,set,tls;
static volatile U GLOBAL site,pc,sp,completed;
static volatile Counter GLOBAL additions,deletions,queries,reads,writes;
EXPOSE(setup) void setup(U g,U size,U r,U l,U s,U b,U len,U add,U sub,U id,U en,U lv,U ge,U se,U tl) {
    guest=g;bytes=size;regs=r;last=l;stop=s;base=b;length=len;
    inc=add;dec=sub;tid=id;enter=en;leave=lv;get=ge;set=se;tls=tl;
}
static inline U load(U p) { return *(Word*)p; }
static inline void put(U p,U v) { *(Word*)p=v; }
EXPOSE(count) U count() { return completed; }
EXPOSE(previous) U previous() { return site; }
EXPOSE(eip) U eip() { return pc; }
EXPOSE(esp) U esp() { return sp; }
EXPOSE(stats) Counter stats(U i) {
    Counter a=additions,b=deletions,c=queries,d=reads,e=writes;
    if (i==0) return a;
    if (i==1) return b;
    if (i==2) return c;
    if (i==3) return d;
    return e;
}
static U loop(U budget,U limit,U thread,U teb) {
    completed=0;
    for (U n=0;n<limit;n++) {
        U status=run(budget);
        if (status!=NeedsHost || load(stop)!=NeedsHost) return status;
        U p=load(regs+32);
        if (p==inc || p==dec || p==tid || p==get || p==set) {
            U a=load(regs+16),cleanup=(p==tid || p==get)?4:8;
            if (!teb || a<65536 || a>bytes-cleanup) return status;
            // The increment destination or TEB field may overlap the original
            // stack. Read the return address and argument before the first write.
            U target=load(guest+a);
            if (target-base>=length) return status;
            U v;
            if (p==tid) {
                v=thread;
                queries++;
            } else if (p==get) {
                v=load(guest+teb+52);
                reads++;
            } else if (p==set) {
                put(guest+teb+52,load(guest+a+4));
                v=0;
                writes++;
            } else {
                U dst=load(guest+a+4);
                if (dst<65536 || dst>bytes-4 || (dst&3)) return status;
                v=load(guest+dst);
                v+=p==inc?1u:~0u; additions+=p==inc;
                deletions+=p!=inc;
                put(guest+dst,v);
            }
            put(regs,v);put(regs+16,a+cleanup);put(regs+32,target);
            pc=target;sp=a+cleanup;
        } else {
            // TLS allocation state and lock ownership stay with the original
            // JS providers. A contention event is consumed once by the caller.
            if ((p!=enter && p!=leave && p!=tls) || !advance(thread,p)) return status;
            pc=load(regs+32);sp=load(regs+16);
        }
        site=load(last);
        completed=n+1;
    }
    return BatchComplete;
}
EXPOSE(burst) U burst(U budget,U limit,U thread,U teb) {
    U status=loop(budget,limit,thread,teb);
    if (completed) charge(completed,site,pc,sp);
    // A final ordinary stop also consumed a poll attempt. The status occupies
    // the low 16 bits. The caller has already capped the batch at its quantum.
    U n=completed+(status!=BatchComplete);
    return status|(n<<16);
}
