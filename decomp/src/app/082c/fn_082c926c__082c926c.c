/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082c926c — S605 CM4 image, flash 0x082C926C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082c926c__082c926c.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #5]
 *   cbnz r3, .L82c9274_082c926c
 *   b.w ext_082c9190
 *   .L82c9274_082c926c:
 *   b.w ext_082c9200
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082c9190(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c9200(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c926c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 5);
    if (r3 != 0)
        goto L82c9274_082c926c;
    return ext_082c9190(a0, a1, a2, a3);
L82c9274_082c926c:
    return ext_082c9200(a0, a1, a2, a3);
}
