/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082bf588 — S705 CM4 image, flash 0x082BF588, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082bf588__082bf588.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb.w r3, [r3, #0x7b]
 *   cmp r3, r0
 *   bhi .L82bf59c_082bf588
 *   cmp r0, #0x10
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 *   .L82bf59c_082bf588:
 *   movs r0, #0
 *   bx lr
 *   .word 0x14241dc0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082bf588(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0x14241dc0;

    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x7b);
    if (r3 > r0) {
        goto L82bf59c_082bf588;
    }
    if (r0 > 0x10) {
        r0 = 0;
    } else {
        r0 = 1;
    }
    return r0;
L82bf59c_082bf588:
    r0 = 0;
    return r0;
}
