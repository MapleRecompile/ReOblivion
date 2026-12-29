// Private trial. Only the pinned late-scan engine has this ABI. The
// offsets for g_mem, the three observers and reob_fault are checked
// against recomp_rep_bulk and run in the linked Wasm, not in guest data.
static U GLOBAL pair_on;
static volatile Counter GLOBAL paired_queries;
EXPOSE(threadPairBatch) void threadPairBatch(U on) { pair_on=on!=0; }
EXPOSE(threadPairCount) Counter threadPairCount() { return paired_queries; }

static inline U after_lock(U budget,U thread) {
    U resume=pc;
    if (resume!=0x6f1a3fu && resume!=0x6dfb1cu &&
        resume!=0x43093cu && resume!=0x444d4bu) return 0;
    if (budget<2 || !thread || tid!=0xc002f0u || guest!=7252800u ||
        bytes!=1073741824u || regs!=1080994712u ||
        last!=1080995136u || stop!=1080995140u) return 0;
    U hooks=guest+bytes;
    if (load(guest-16)!=guest || load(stop)!=NeedsHost ||
        (load(hooks+4)|load(hooks+8)|load(hooks+12)|load(hooks+80))) return 0;
    // Read the slot only after Enter synchronized the lock image. Reject
    // a CALL push that would alter any byte of that import.
    U dst=sp-4,slot=0x9eb0d0u;
    if (dst<65536 || dst>bytes-4 || (dst<slot+4 && dst+4>slot) ||
        load(guest+slot)!=tid) return 0;
    // Every access below has been checked. The second stop consumes
    // a logical turn and leaves ESP unchanged after stdcall cleanup.
    put(guest+dst,resume+6);
    put(last,resume);
    put(regs,thread);
    put(regs+32,resume+6);
    pc=resume+6;
    queries++;
    paired_queries++;
    return 1;
}
