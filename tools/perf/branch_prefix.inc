// Fixture only. The original hot functions and the guarded copies use the
// same stack layout and watchpoint machinery in two independent instances.
unsigned reob_fault;
static unsigned hits,prev,seen;
static X86 cpu;
static uint8_t arena[12<<20];
extern "C" {
uint8_t *g_mem=arena;
unsigned g_watch_base,g_watch_len,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(unsigned a,unsigned n,uint64_t v){seen=seen*31+a+n+(unsigned)v;}
void reset(unsigned mask){
    g_watch_len=mask&1 ? sizeof(arena) : 0;
    g_dirty_count=(mask>>1)&1;
    g_dirty[0]={0,sizeof(arena),sizeof(arena),0};
    recomp_frame_watch=mask&4;
    reob_fault=mask&8;
    prev=seen=0;
}
unsigned watch(){return seen;}
unsigned dirty(){return (unsigned)g_dirty;}
unsigned regs(){return (unsigned)&cpu;}
unsigned guest(){return (unsigned)arena;}
unsigned bytes(){return sizeof(cpu);}
unsigned last(){return prev;}
unsigned count(){return hits;}
}
