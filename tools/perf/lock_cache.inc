// Keep records in private Wasm globals, never the shared linear memory.
// Each hit must be visible even if the next run traps before burst returns.
#define LOCK_SLOT(i) static volatile U GLOBAL lock_addr##i,lock_owner##i,lock_depth##i,lock_spin##i
LOCK_SLOT(0);
LOCK_SLOT(1);
LOCK_SLOT(2);
LOCK_SLOT(3);
#undef LOCK_SLOT
static volatile Counter GLOBAL lock_enters,lock_leaves;

EXPOSE(lockSet) void lockSet(U i,U p,U owner,U depth,U spin) {
    if (!p) owner=depth=spin=0;
#define SET_SLOT(n) if (i==n) { lock_addr##n=p; lock_owner##n=owner; \
    lock_depth##n=depth; lock_spin##n=spin; return; }
    SET_SLOT(0)
    SET_SLOT(1)
    SET_SLOT(2)
    SET_SLOT(3)
#undef SET_SLOT
}
EXPOSE(lockGet) U lockGet(U i,U field) {
    if (field>1) return 0;
#define GET_SLOT(n) if (i==n) return field ? lock_depth##n : lock_owner##n;
    GET_SLOT(0)
    GET_SLOT(1)
    GET_SLOT(2)
    GET_SLOT(3)
#undef GET_SLOT
    return 0;
}
EXPOSE(lockCount) Counter lockCount(U leave) {
    return leave ? lock_leaves : lock_enters;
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
    if (exiting) lock_leaves++; else lock_enters++;
    return 1;
}
