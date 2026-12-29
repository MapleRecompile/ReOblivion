// Local fixture. Start immediately after 934459's InterlockedIncrement
// returns. Stop on the first unextracted target, including a release or sort.
using U = unsigned;
static const U inc=0xce0010, dec=0xce0020, resume=0x934463;
static U adds,subs,site,pc,esp;
extern "C" U stats(U i) {
    return i==0?adds:i==1?subs:i==2?site:i==3?pc:esp;
}
static inline bool valid(U p,U n) {
    return p>=65536 && p<=sizeof(arena)-n;
}
static inline bool separate(U p,U n,U base,U bytes) {
    return p+n<=base || p>=base+bytes;
}

// Exactly two successful polls: up to 9 blocks to DEC, then 4 to INC.
// Only called at resume, after the caller has reserved those polls.
static bool pair(U budget) {
    const U sp=cpu.r[4],base=cpu.r[3],old=cpu.r[6],pos=cpu.r[7];
    if(budget<9 || g_watch_len || g_dirty_count || recomp_frame_watch || reob_fault ||
       !valid(sp-8,36) || !valid(base,20) || !valid(old,9) || (old&3) ||
       !separate(sp-8,36,0x9eb078,8) || !separate(old+4,4,0x9eb078,8) ||
       !separate(old+4,4,sp-8,36) ||
       rd32(0x9eb078)!=inc || rd32(0x9eb07c)!=dec) return false;
    const U index=rd32(sp+16), size=rd32(sp+20);
    if(index>=0x3fffffff || index+1>=size) return false;
    const bool active=rd8(old+8)==1;
    if((active && pos<index) || (!active && pos>index && budget<10)) return false;

    // [sp+16] gets the new index before the array lookup. The old
    // reference count subsequently changes before the pointer is reread.
    const U array=rd32(base+16), offset=(index+1)*4;
    if(!separate(base+16,4,sp+16,4) || array>sizeof(arena) || offset>sizeof(arena)-array) return false;
    const U slot=array+offset;
    if(!valid(slot,4) || !separate(slot,4,sp-8,36) || !separate(slot,4,old+4,4)) return false;
    const U next=rd32(slot), count=rd32(old+4);
    if(next==old || (next&3) || !valid(next,8) || count<=1 ||
       !separate(next+4,4,sp-8,36) || !separate(next+4,4,0x9eb078,8)) return false;
    const U result=rd32(next+4)+1;
    // Preserve both reference updates and final CALL arguments even though
    // the decrement call's stack words are overwritten by the increment.
    wr32(sp+16,index+1);
    wr32(sp-4,old+4);wr32(sp-8,0x93443a);
    wr32(old+4,count-1);
    wr32(sp+24,next);
    wr32(sp-4,next+4);wr32(sp-8,resume);
    wr32(next+4,result);
    cpu.r[0]=result;cpu.r[1]=next+4;cpu.r[2]=old+4;
    cpu.r[5]=slot;cpu.r[6]=next;
    if(!active && pos>index) cpu.r[7]=index;
    // AF survives all TESTs after CMP old,[slot]. Other flags come
    // from TEST next,next at 93444a, not the final INC in the host.
    cpu.eflags_af=((old^next^(old-next))>>4)&1;
    cpu.eflags_cf=cpu.eflags_of=cpu.eflags_zf=0;
    cpu.eflags_sf=next>>31;cpu.eflags_pf=parity8(next);
    site=prev=0x934459;pc=resume;esp=sp;
    adds++;subs++;hits++;
    return true;
}

// Model scalar_sidecar.c's valid stack and guest return checks. No dispatch
// outside the extracted zone, no JS callbacks and no thread scheduling here.
static U burst(U budget,U limit,bool trial) {
    adds=subs=site=pc=esp=prev=0;
    while(limit) {
        if(trial && limit>=2 && cpu.eip==resume && pair(budget)) {
            limit-=2;
            continue;
        }
        if(!budget || reob_fault) return 1;
        U left=budget-1;
        prev=cpu.eip;
        if(!zone_00934400(&cpu,cpu.eip,left,prev)) return 2;
        const bool add=cpu.eip==inc;
        if(!add && cpu.eip!=dec) return left?3:1;
        // The driver needs an additional unit to recognize a host stub.
        if(!left) return 1;
        U sp=cpu.r[4];
        if(!valid(sp,8)) return 4;
        U dst=rd32(sp+4),ret=rd32(sp);
        if(!valid(dst,4) || (dst&3) || ret-0x400000>=0x575000) return 4;
        U v=rd32(dst)+(add?1u:~0u);
        __builtin_memcpy(arena+dst,&v,4);
        cpu.r[0]=v;cpu.r[4]=esp=sp+8;cpu.eip=pc=ret;
        site=prev;adds+=add;subs+=!add;
        limit--;
    }
    return 0;
}
extern "C" U probe(U rounds,U budget,U limit,U trial) {
    const auto input=cpu;
    // Only synthetic timing runs repeat. Reset the loop index along with
    // registers while allowing the reference counts to evolve.
    const bool repeat=rounds>1;
    const U index=repeat ? rd32(cpu.r[4]+16) : 0;
    U status=0;
    hits=0;
    while(rounds--) {
        cpu=input;
        if(repeat) wr32(cpu.r[4]+16,index);
        status=burst(budget,limit,trial);
    }
    return status;
}
