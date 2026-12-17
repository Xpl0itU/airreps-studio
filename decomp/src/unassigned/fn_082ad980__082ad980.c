/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ad980 — S605 CM4 image, flash 0x082AD980, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ad980__082ad980.c.
 *
 * Original disassembly:
 *   ldrb r3, [r1]
 *   cmp r3, #1
 *   bne .L82ad992_082ad980
 *   ldr r2, [pc, #0xc]
 *   lsl.w r0, r3, r0
 *   ldr r3, [r2, #4]
 *   orrs r3, r0
 *   str r3, [r2, #4]
 *   .L82ad992_082ad980:
 *   bx lr
 *   .word 0x14241f00  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ad980(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)a1;
    if (r3 != 1)
        goto L82ad992_082ad980;
    {
        uint32_t r2 = 0x14241f00u;
        uint32_t r0 = r3 << a0;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4);
        r3 = r3 | r0;
        *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r3;
        return r0;
    }
L82ad992_082ad980:
    return a0;
}
