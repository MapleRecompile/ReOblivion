// Pair only two consecutive turns already granted by the scheduler. Enter
// has committed. A miss leaves its continuation for ordinary run(budget).
static U GLOBAL lists_on;
static volatile Counter GLOBAL list_counts,list_filters,list_nodes;
EXPOSE(listsMode) void listsMode(U enabled) { lists_on=enabled!=0; }
EXPOSE(listsTotal) Counter listsTotal(U i) {
    Counter a=list_counts,b=list_filters,c=list_nodes;
    return i==0 ? a : i==1 ? b : c;
}

static __attribute__((noinline)) U list_leave(U budget,U thread,U teb) {
    const U lock=0xad5b00,slot=0x9eb074,filter=pc==0x41e5d2;
    const U stack=sp, dst=stack+(filter?4:0)-12;
    // Same observer ABI as lock_query.inc. Require a pinned engine in JS.
    if (budget<4 || guest!=7252800u || bytes!=1073741824u ||
        regs!=1080994712u || last!=1080995136u || stop!=1080995140u ||
        leave!=0xc00180 || load(guest-16)!=guest || load(stop)!=NeedsHost ||
        load(guest+slot)!=leave || stack<65548 || stack>bytes-12 ||
        (dst<slot+4 && dst+12>slot) || (dst<lock+24 && dst+12>lock)) return 0;
    U hooks=guest+bytes;
    if (load(hooks+4)|load(hooks+8)|load(hooks+12)|load(hooks+80)) return 0;
    // Reuse the existing slot and its authoritative recursion state.
#define HELD(i) (lock_addr##i==lock && lock_owner##i==thread && lock_depth##i)
    if (!(HELD(0)||HELD(1)||HELD(2)||HELD(3))) return 0;
#undef HELD
    U obj=load(regs+(filter?24:28));
    if (obj<65536 || obj>bytes-8) return 0;
    U node=load(guest+obj+4),count=0,af=load(regs+56),index=0;
    U edx=load(regs+8),reject=0;
    // Entry, CALL wrapper, indirect CALL and NeedsHost recognition.
    U cost=4+(node!=0);
    if (node && filter)
        edx=(edx&0xffffff00u)|*(unsigned char*)(guest+stack+8);
    while (node) {
        if (node<65536 || node>bytes-12 || count==64 || cost>=budget) return 0;
        ++count;
        if (filter) {
            // TEST DL, CMP type and the live jump table, then next node.
            index=(U)*(unsigned char*)(guest+node+4)-0x12u;
            af=((index^0x43u^(index-0x43u))>>4)&1;
            cost+=2;
            if (index>0x43u) {reject=1;break;}
            U table=(edx&255)?0x41e640u:0x41e68cu;
            U which=*(unsigned char*)(guest+table+8+index);
            U target=load(guest+table+4*which);
            ++cost;
            if (target==0x41e62eu) {reject=1;break;}
            if (target!=0x41e618u) return 0;
        } else {
            // INC ESI supplies AF, even though the following TEST clears CF.
            af=(count&15)==0;
        }
        node=load(guest+node+8);
        ++cost;
    }
    if (cost>budget) return 0;
    // Only a rejecting filter ends on CMP. All other paths TEST a null link.
    U result=reject?index-0x43u:0;
    put(regs+36,reject && index<0x43u);
    put(regs+40,result==0);
    put(regs+44,result>>31);
    put(regs+48,0); // index is in [-18,237]
    put(regs+52,!__builtin_parity(result&255));
    put(regs+56,af);
    put(regs+4,lock);
    put(regs+8,edx);
    put(regs+24,filter?load(guest+stack):count);
    put(guest+dst+8,filter?(reject?0x41e638:0x41e629):0x41cb92);
    put(guest+dst+4,lock);
    put(guest+dst,0x401027);
    put(regs+16,dst);
    put(last,0x401020);
    // The stack, return PC and resident slot are known valid. Never perform
    // a second JS release or drop this turn from the scheduler's charge.
    if (!lock_fast(leave,thread,teb)) __builtin_trap();
    list_counts+=!filter;
    list_filters+=filter;
    list_nodes+=count;
    return 1;
}
