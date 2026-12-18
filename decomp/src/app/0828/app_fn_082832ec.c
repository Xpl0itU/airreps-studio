/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_082832ec — S865 CM4 image, flash 0x082832EC, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082832ec__082832ec.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   cbz r0, .L82832f6_082832ec
 *   b.w ext_081fc658
 *   .L82832f6_082832ec:
 *   bx lr
 *   .word 0x142418c0  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc658(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_082832ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142418c0u; /* ldr r3, [pc, #8] — literal pool value */
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);

    if (r0 == 0) {
        goto L82832f6_082832ec;
    }
    return ext_081fc658(r0, a1, a2, r3);

L82832f6_082832ec:
    return r0;
}
