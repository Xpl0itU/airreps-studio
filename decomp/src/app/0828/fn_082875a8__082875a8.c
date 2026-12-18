/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082875a8 — S605 CM4 image, flash 0x082875A8, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082875a8__082875a8.c.
 *
 * Original disassembly:
 *   ldrh r0, [r1, #2]
 *   cbnz r0, .L82875b2_082875a8
 *   ldrb r3, [r1]
 *   strb r3, [r2]
 *   bx lr
 *   .L82875b2_082875a8:
 *   ldr r0, [pc, #4]
 *   bx lr
 *   .word 0x03fffff1  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082875a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 2);
    if (r0 != 0) {
        return 0x03fffff1;
    }
    uint8_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1);
    *(uint8_t *)((uintptr_t)a2) = r3;
    return r0;
}
