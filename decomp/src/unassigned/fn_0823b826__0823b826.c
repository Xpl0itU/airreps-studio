/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823b826 — S605 CM4 image, flash 0x0823B826, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823b826__0823b826.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L823b832_0823b826
 *   bl ext_0823c222
 *   strb r0, [r4]
 *   .L823b832_0823b826:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823c222(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823b826(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r4 = a0;

    if (r0 == 0) {
        goto L823b832_0823b826;
    }
    r0 = ext_0823c222(r0, a1, a2, a3);
    *(uint8_t *)(uintptr_t)r4 = (uint8_t)r0;
L823b832_0823b826:
    return r0;
}
