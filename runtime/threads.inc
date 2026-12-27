// Included in the post-window driver only. A host turn always sees cpu.r at
// one address, including while a callback on another thread is suspended.
struct Context {
    X86 state;
    uint32_t site, fault;
    Stop stopped;
};
static Context contexts[thread_slots];
static bool live[thread_slots];
static uint32_t current;

// Stable addresses of the current context, including after thread_switch.
// Host views read these fields only after run() has returned.
const uint32_t* last_address() { return &previous; }
const Stop* stop_address() { return &reason; }

void enter(uint32_t target) {
    for (auto& used : live) used = false;
    current = 0;
    live[0] = true;
    start_cpu(cpu, 0, target);
    previous = reob_fault = 0;
    reason = Budget;
}

uint32_t thread_prepare(uint32_t slot, uint32_t target, uint32_t arg) {
    if (!live[0] || !slot || slot >= thread_slots || live[slot] || !thread_entry(target)) return 0;
    auto& ctx = contexts[slot];
    ctx = {};
    start_cpu(ctx.state, slot, target);
    const uint32_t teb = ctx.state.fs_base;
    const uint32_t bottom = rd32(teb + 8);
    const uint32_t sp = ctx.state.r[4];
    // A newly committed stack must not expose bytes from a retired thread.
    __builtin_memset(arena + bottom, 0, sp - bottom);
    __builtin_memset(arena + sp + 4, 0, rd32(teb + 4) - sp - 4);
    wr32(sp + 4, arg);
    live[slot] = true;
    return teb;
}

uint32_t thread_switch(uint32_t slot) {
    if (slot >= thread_slots || !live[slot]) return 0;
    if (current == slot) return 1;
    contexts[current] = {cpu, previous, reob_fault, reason};
    const auto& ctx = contexts[slot];
    cpu = ctx.state;
    previous = ctx.site;
    reob_fault = ctx.fault;
    reason = ctx.stopped;
    current = slot;
    return 1;
}

uint32_t thread_retire(uint32_t slot) {
    if (!slot || slot >= thread_slots || !live[slot] || current == slot ||
        contexts[slot].stopped != Returned) return 0;
    live[slot] = false;
    contexts[slot] = {};
    return 1;
}

// Diagnostic only. Keep run() unchanged for ordinary game execution.
// A low-bit collision just causes another JS-side exact PC check.
uint32_t run(uint32_t budget);
static uint8_t pc_filter[4096];
static uint32_t watched_left;
uint8_t *watch_filter() { return pc_filter; }
uint32_t watch_left() { return watched_left; }
uint32_t run_watched(uint32_t budget) {
    uint32_t status = Budget;
    while (budget) {
        --budget;
        status = run(1);
        if (status != Budget || pc_filter[cpu.eip & 4095u]) break;
    }
    watched_left = budget;
    return status;
}
