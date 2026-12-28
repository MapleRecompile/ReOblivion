// Optional experiment, linked after run() in the same translation unit.
// One call still completes at most one guest import. Leave the driver's
// NeedsHost stop and last block intact, just as the JS provider would.
extern "C" uint32_t run_interlocked_v1(uint32_t budget, uint32_t inc, uint32_t dec) {
    const uint32_t status = run(budget);
    if (status != NeedsHost || reob_fault) return status;
    const uint32_t pc = cpu.eip;
    if ((pc != inc && pc != dec) || pc < stub_base || pc >= stub_end ||
        g_watch_len || g_dirty_count || recomp_frame_watch) return status;
    // Failed checks return the unmodified import for the ordinary JS
    // validator, which reports the original error and preserves the frame.
    const uint32_t esp = cpu.r[R_ESP];
    if (esp < 65536u || esp > GUEST_SIZE - 8) return status;
    const uint32_t next = rd32(esp);
    if (next - image_base >= image_size) return status;
    const uint32_t addr = rd32(esp + 4);
    if (addr < 65536u || addr > GUEST_SIZE - 4 || (addr & 3)) return status;
    // Snapshot both arguments before writing. The target can alias either
    // stack word. The cooperative guest has one CPU and no shared memory.
    const uint32_t value = rd32(addr) + (pc == inc ? 1u : ~0u);
    wr32(addr, value);
    cpu.r[R_EAX] = value;
    cpu.r[R_ESP] = esp + 8;
    cpu.eip = next;
    return pc == inc ? 0x1001u : 0x1002u;
}
