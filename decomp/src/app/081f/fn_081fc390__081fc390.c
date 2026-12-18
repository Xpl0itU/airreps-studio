/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 62 seeded input cases (66 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fc390 — S705 CM4 image, flash 0x081FC390, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fc390__081fc390.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r3, [r3]
 *   cbz r3, .L81fc398_081fc390
 *   bx r3
 *   .L81fc398_081fc390:
 *   bx lr
 *   .word 0x14231d48  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fc390(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14231d48u;
    if (r3 != 0) {
        return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(a0, a1, a2, r3);
    }
    return a0;
}
