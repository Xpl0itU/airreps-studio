/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833ef24 — S605 CM4 image, flash 0x0833EF24, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833ef24__0833ef24.c.
 *
 * Original disassembly:
 *   cbz r2, .L833ef2e_0833ef24
 *   subs r0, r1, r0
 *   str r0, [r2]
 *   movs r0, #0
 *   bx lr
 *   .L833ef2e_0833ef24:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833ef24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 0) {
        goto L833ef2e_0833ef24;
    }
    uint32_t r0 = a1 - a0;
    *(uint32_t *)(uintptr_t)a2 = r0;
    r0 = 0;
    return r0;
L833ef2e_0833ef24:
    return 0xffffffffu;
}
