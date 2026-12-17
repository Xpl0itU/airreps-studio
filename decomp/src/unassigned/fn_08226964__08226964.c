/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08226964 — S605 CM4 image, flash 0x08226964, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08226964__08226964.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L822696e_08226964
 *   ldrb r0, [r3, #1]
 *   bx lr
 *   .L822696e_08226964:
 *   movs r0, #3
 *   bx lr
 *   .word 0x14235544  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08226964(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14235544u;
    r3 = *(uint32_t *)(uintptr_t)r3;
    if (r3 == 0) {
        return 3;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
}
