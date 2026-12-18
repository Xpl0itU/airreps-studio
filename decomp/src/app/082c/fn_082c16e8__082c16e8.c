/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082c16e8 — S605 CM4 image, flash 0x082C16E8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082c16e8__082c16e8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb.w r3, [r3, #0x7b]
 *   cmp r3, r0
 *   bhi .L82c16fc_082c16e8
 *   cmp r0, #0x10
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 *   .L82c16fc_082c16e8:
 *   movs r0, #0
 *   bx lr
 *   .word 0x14241da0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c16e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241da0u;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x7b);
    if (r3 > a0)
        goto L82c16fc_082c16e8;
    if (a0 > 0x10)
        return 0;
    return 1;
L82c16fc_082c16e8:
    return 0;
}
