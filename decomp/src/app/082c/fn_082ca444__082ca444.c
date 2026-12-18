/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ca444 — S605 CM4 image, flash 0x082CA444, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ca444__082ca444.c.
 *
 * Original disassembly:
 *   ldr r3, [r1]
 *   cbz r3, .L82ca456_082ca444
 *   ldr r3, [r3, #4]
 *   subs r0, #7
 *   lsr.w r0, r3, r0
 *   and.w r0, r0, #1
 *   bx lr
 *   .L82ca456_082ca444:
 *   mov r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ca444(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = *(uint32_t *)(uintptr_t)a1;
    if (r3 == 0)
        goto L82ca456_082ca444;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r0 = r0 - 7;
    r0 = r0 & 0xff;
    r0 = r0 >= 32 ? 0 : (r3 >> r0);
    r0 = r0 & 1;
    return r0;
L82ca456_082ca444:
    r0 = r3;
    return r0;
}
