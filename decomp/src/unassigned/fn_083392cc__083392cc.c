/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_083392cc — S605 CM4 image, flash 0x083392CC, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_083392cc__083392cc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   cbz r2, .L83392da_083392cc
 *   ldr r1, [r3]
 *   ldr r2, [r1, #0x48]
 *   adds r2, #1
 *   str r2, [r1, #0x48]
 *   .L83392da_083392cc:
 *   ldr r0, [r3]
 *   bx lr
 *   .word 0x1420af60  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083392cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)(uintptr_t)0x1420af60;
    if (r2 == 0) {
        goto L83392da_083392cc;
    }
    uint32_t r1 = *(uint32_t *)(uintptr_t)0x1420af60;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 0x48);
    r2 = r2 + 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 0x48) = r2;
L83392da_083392cc:
    return *(uint32_t *)(uintptr_t)0x1420af60;
}
