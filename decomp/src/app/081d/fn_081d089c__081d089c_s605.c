/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d089c — S605 CM4 image, flash 0x081D089C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d089c__081d089c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   cbz r1, .L81d08aa_081d089c
 *   movs r2, #3
 *   str r2, [r3, #0x50]
 *   movs r2, #1
 *   strb r2, [r3, #0x16]
 *   bx lr
 *   .L81d08aa_081d089c:
 *   str r1, [r3, #0x50]
 *   strb r1, [r3, #0x16]
 *   bx lr
 *   .word 0xa21e0000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d089c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa21e0000u;
    if (a1 == 0) {
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = a1;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x16) = (uint8_t)a1;
    } else {
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = 3;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x16) = 1;
    }
    return a0;
}
