// Bounded block-at-a-time driver. All guest pointers remain 32-bit virtual addresses.
#include "layout.h"
#include "x86.h"
#include "initializers/initializers.h"
#include "dispatch.inc"

alignas(16) static uint8_t arena[GUEST_SIZE];
uint8_t *g_mem = arena;
const int recomp_resumable_stacks = 1;
uint32_t g_watch_base, g_watch_len, g_dirty_count, recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t, uint32_t, uint64_t) { __builtin_trap(); }
void recomp_callback_return(X86 *) { __builtin_trap(); }
int recomp_rep_bulk(X86 *, uint32_t, int) { return 0; }

static X86 cpu;
static uint32_t previous;
enum Stop : uint32_t { Budget, Returned, NeedsHost, UnmappedPC, InvalidPC };
static Stop reason;
static const uint32_t modules[] = {image_base, image_size, image_entry};

extern "C" {
uint8_t *guest() { return arena; }
uint32_t capacity() { return sizeof(arena); }
uint32_t cpu_bytes() { return sizeof(cpu); }
uint32_t *regs() { return cpu.r; }
uint32_t module_count() { return 1; }
const uint32_t *module_table() { return modules; }
void initialize_sections() { reob_initialize(arena); }
void bind_imports() { reob_bind(arena); }
uint32_t init_tls(uint32_t slot) { return reob_tls(arena, slot); }
uint32_t last() { return previous; }
uint32_t pc() { return cpu.eip; }
uint32_t stop_reason() { return reason; }
uint32_t flags() { return x86_get_eflags(&cpu); }
double st0() { return ST((&cpu), 0); }
uint32_t probe_version() { return 1; }

void enter(uint32_t target) {
    cpu = {};
    cpu.fpu_cw = 0x37f;
    cpu.fpu_tag = 0xffff;
    cpu.fs_base = init_tls(0);
    x86_set_eflags(&cpu, 0x202);
    cpu.eip = target;
    cpu.r[4] = rd32(cpu.fs_base + 4) - 0x100;
    wr32(cpu.r[4], return_sentinel);
    reason = Budget;
    previous = 0;
}

uint32_t run(uint32_t budget) {
    while (budget--) {
        const uint32_t target = cpu.eip;
        if (target == return_sentinel) return reason = Returned;
        if (target >= stub_base && target < stub_end && !(target & 15))
            return reason = NeedsHost;
        if (target < image_base || target - image_base >= image_size)
            return reason = InvalidPC;
        previous = target;
        if (!dispatch(&cpu, target)) return reason = UnmappedPC;
    }
    return reason = Budget;
}
}
