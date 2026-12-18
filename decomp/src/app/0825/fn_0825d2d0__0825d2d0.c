/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825d2d0 — S605 CM4 image, flash 0x0825D2D0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825d2d0__0825d2d0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   cbz r0, .L825d2da_0825d2d0
 *   ldrb.w r0, [r0, #0x27]
 *   .L825d2da_0825d2d0:
 *   bx lr
 *   .word 0x1423aea4  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825d2d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423aea4;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3);
    if (r0 == 0) {
        return 0;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x27);
}
