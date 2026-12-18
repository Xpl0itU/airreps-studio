/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082538a8 — S605 CM4 image, flash 0x082538A8, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082538a8__082538a8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   cbz r0, .L82538b0_082538a8
 *   ldrb r0, [r0, #4]
 *   .L82538b0_082538a8:
 *   bx lr
 *   .word 0x1423ab44  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082538a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x1423ab44;
    if (r0 == 0) {
        return r0;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4);
}
