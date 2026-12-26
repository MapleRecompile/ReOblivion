// Appended after the translated functions in a temporary translation unit.
static uint8_t memory[0xade000];
uint8_t *g_mem = memory;
const int recomp_resumable_stacks = 1;
void recomp_callback_return(X86 *) { __builtin_trap(); }
void recomp_jump(X86 *, uint32_t) { __builtin_trap(); }
void recomp_call(X86 *c, uint32_t target) {
    if (target != 0x53bd30) __builtin_trap();
    fn_0053bd30(c);
    if (c->eip != 0x5d30db) __builtin_trap();
}

uint32_t g_watch_base, g_watch_len, g_dirty_count = 1;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t, uint32_t, uint64_t) { __builtin_trap(); }
static uint32_t state[16];
extern "C" uint32_t *registers() { return state; }
extern "C" uint8_t *guest() { return memory; }
extern "C" void evaluate(uint32_t pc) {
    X86 cpu{};
    __builtin_memcpy(cpu.r, state, sizeof(cpu.r));
    x86_set_eflags(&cpu, state[8]);
    cpu.eip = pc;
    cpu.fpu_cw = 0x37f;
    cpu.fpu_tag = 0xffff;
    g_dirty[0] = {0, sizeof(memory), 0xffffffff, 0};
    dispatch(&cpu);
    state[14] = g_dirty[0].lo;
    state[15] = g_dirty[0].hi;
    __builtin_memcpy(state, cpu.r, sizeof(cpu.r));
    state[8] = x86_get_eflags(&cpu);
    state[9] = cpu.eip;
    state[10] = cpu.fpu_top;
    state[11] = cpu.fpu_cw;
    __builtin_memcpy(state + 12, &cpu.st[cpu.fpu_top], sizeof(double));
}
