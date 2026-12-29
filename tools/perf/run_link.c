// Three separately compiled objects. Only the linkage of run changes.
typedef unsigned U;
typedef struct {
    U r[9], last, stop, calls, charged, bursts, errors;
} State;
#define CPU ((volatile State *)0x2000)
#define SP 0x12000u
#define TARGET 0x402020u
#define INC 0xc00190u
#define DEC 0xc001a0u
#define TID 0xc002f0u

#if defined(CALLEE)
__attribute__((noinline,export_name("run"))) U run(U budget) {
    U n=++CPU->calls;
    if (budget==1) return n;
    if (!budget || CPU->r[8]!=TARGET) return 1;
    CPU->last=TARGET-5;
    CPU->r[4]=SP;
    CPU->r[8]=budget==2 ? TID : (n&1 ? INC : DEC);
    CPU->stop=2;
    return 2;
}
#elif defined(CALLER)
#include "scalar_sidecar.c"

EXPOSE(drive) U drive(U mode,U turns) {
    U result=0;
    if (mode==1) {
        for (U i=0;i<turns;i++) result+=run(mode);
    } else {
        while (turns) {
            U limit=turns<32 ? turns : 32;
            U reply=burst(mode,limit,7,0x14000);
            if (reply!=((limit<<16)|BatchComplete)) return ~0u;
            result+=reply>>16;
            turns-=limit;
        }
    }
    return result;
}
#elif defined(CALLBACKS)
// Both variants settle a batch in Wasm, without a JS call in the timed loop.
void charge(U n,U site,U pc,U sp) {
    CPU->charged+=n;
    CPU->bursts++;
    if (site!=TARGET-5 || pc!=TARGET || (sp!=SP+4 && sp!=SP+8)) CPU->errors++;
}
U advance(U thread,U pc) { CPU->errors++; return 0; }
#endif
