// x86.h calls this before its element loop. Returning zero must leave all
// state untouched, including overlapping copies that propagate earlier stores.
int recomp_rep_bulk(X86* c, uint32_t width, int stos) {
    if (stos || c->eflags_df || g_watch_len || g_dirty_count || recomp_frame_watch)
        return 0;
    if (width != 1 && width != 2 && width != 4) return 0;
    const uint64_t bytes = uint64_t(c->r[R_ECX]) * width;
    if (bytes < RECOMP_REP_BULK_MIN || bytes > GUEST_SIZE) return 0;
    const uint32_t src = c->r[R_ESI], dst = c->r[R_EDI], n = uint32_t(bytes);
    if (src < GUEST_NULL_LIMIT || dst < GUEST_NULL_LIMIT ||
        src > GUEST_SIZE - n || dst > GUEST_SIZE - n) return 0;
    if (src < dst + n && dst < src + n) return 0;
    __builtin_memcpy(RECOMP_GUEST_BASE + dst, RECOMP_GUEST_BASE + src, n);
    c->r[R_ESI] += n;
    c->r[R_EDI] += n;
    c->r[R_ECX] = 0;
    return 1;
}
