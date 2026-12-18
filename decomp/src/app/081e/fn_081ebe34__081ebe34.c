/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ebe34 — S605 CM4 image, flash 0x081EBE34, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ebe34__081ebe34.c.
 *
 * Original disassembly:
 *   cmp r0, #0xf
 *   bhi .L81ebe40_081ebe34
 *   ldr r3, [pc, #0x14]
 *   str.w r1, [r3, r0, lsl #2]
 *   bx lr
 *   .L81ebe40_081ebe34:
 *   ldr r1, [pc, #0x10]
 *   movw.w r2, #0x355
 *   add.w r0, r1, #0x3a
 *   b.w ext_082661f8
 *   .word 0x14230c2c  @ pool +0x1c
 *   .word 0x0602077f  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ebe34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    if (r0 > 0xf) {
        goto L81ebe40_081ebe34;
    }
    r3 = 0x14230c2cu;
    *(uint32_t *)((uint8_t *)(uintptr_t)(r3 + (r0 << 2))) = r1;
    return r0;
L81ebe40_081ebe34:
    r1 = 0x0602077fu;
    r2 = 0x355;
    r0 = r1 + 0x3a;
    return ext_082661f8(r0, r1, r2, r3);
}
