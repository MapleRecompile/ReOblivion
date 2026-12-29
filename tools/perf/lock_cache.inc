// Keep records in private Wasm globals, never the shared linear memory.
// Each hit must be visible even if the next run traps before burst returns.
#define LOCK_SLOT(i) static volatile U GLOBAL lock_addr##i,lock_owner##i,lock_depth##i,lock_spin##i
LOCK_SLOT(0);
LOCK_SLOT(1);
LOCK_SLOT(2);
LOCK_SLOT(3);
#undef LOCK_SLOT
static volatile Counter GLOBAL lock_enters,lock_leaves;

// A Wasm global cannot be addressed indirectly. Avoid LLVM turning
// same-shaped stores in different arms into a table of pointers.
#define WRITE_SLOT(n) static __attribute__((noinline)) void write_slot##n(U p,U owner,U depth,U spin) { \
    lock_addr##n=p; lock_owner##n=owner; lock_depth##n=depth; lock_spin##n=spin; }
WRITE_SLOT(0)
WRITE_SLOT(1)
WRITE_SLOT(2)
WRITE_SLOT(3)
#undef WRITE_SLOT
EXPOSE(lockSet) void lockSet(U i,U p,U owner,U depth,U spin) {
    if (!p) owner=depth=spin=0;
#define SET_SLOT(n) if (i==n) { write_slot##n(p,owner,depth,spin); return; }
    SET_SLOT(0)
    SET_SLOT(1)
    SET_SLOT(2)
    SET_SLOT(3)
#undef SET_SLOT
}
EXPOSE(lockGet) U lockGet(U i,U field) {
    if (field>1) return 0;
    U a=lock_owner0,b=lock_owner1,c=lock_owner2,d=lock_owner3;
    U e=lock_depth0,f=lock_depth1,g=lock_depth2,h=lock_depth3;
    U owner=i==0?a:i==1?b:i==2?c:d;
    U depth=i==0?e:i==1?f:i==2?g:h;
    return i>3?0:field?depth:owner;
}
EXPOSE(lockCount) Counter lockCount(U leave) {
    Counter in=lock_enters,out=lock_leaves;
    return leave ? out : in;
}

static inline U lock_fast(U p,U thread,U teb) {
    U a=load(regs+16);
    if ((p!=enter && p!=leave) || !thread || !teb || bytes<24 || a<65536 || a>bytes-8) return 0;
    // The lock image can overwrite both stack words. Snapshot them first.
    U target=load(guest+a),addr=load(guest+a+4);
    if (target-base>=length || addr<65536 || addr>bytes-24 || (addr&3)) return 0;
    U exiting=p==leave,owner,depth,spin;
    // As in critical.mjs, the record is authoritative even if the guest
    // has overwritten the mirror. A miss leaves all state for JS to handle.
#define TRY_SLOT(n) if (addr==lock_addr##n) { \
        owner=lock_owner##n; depth=lock_depth##n; spin=lock_spin##n; \
        if ((!owner)!=(!depth) || (owner && owner!=thread) || \
            (exiting ? !depth : depth==~0u)) return 0; \
        depth+=exiting ? ~0u : 1u; \
        lock_owner##n=owner=depth ? thread : 0; \
        lock_depth##n=depth; \
        goto hit; \
    }
    TRY_SLOT(0)
    TRY_SLOT(1)
    TRY_SLOT(2)
    TRY_SLOT(3)
#undef TRY_SLOT
    return 0;
hit:
    addr+=guest;
    put(addr,0); put(addr+4,depth-1); put(addr+8,depth);
    put(addr+12,owner); put(addr+16,0); put(addr+20,spin);
    put(regs,!exiting); put(regs+16,a+8); put(regs+32,target);
    pc=target; sp=a+8;
    lock_leaves+=exiting;
    lock_enters+=!exiting;
    return 1;
}
