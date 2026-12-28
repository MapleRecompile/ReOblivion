// Private paired-host experiment. One run() budget per scheduler turn.
// Publish the last committed state before the next guest block can trap.
static volatile uint32_t completed_refs[5];
extern "C" volatile uint32_t* ref_result() { return completed_refs; }
extern "C" uint32_t run_refs(uint32_t budget,uint32_t inc,uint32_t dec,uint32_t limit) {
    uint32_t adds=0,subs=0;
    completed_refs[0]=0;
    completed_refs[1]=0;
    while (limit--) {
        const uint32_t status=run_interlocked_v1(budget,inc,dec);
        if (status==0x1001u) completed_refs[0]=++adds;
        else if (status==0x1002u) completed_refs[1]=++subs;
        else return status;
        completed_refs[2]=cpu.eip;
        completed_refs[3]=previous;
        completed_refs[4]=cpu.r[R_ESP];
    }
    return 0x1003u;
}
