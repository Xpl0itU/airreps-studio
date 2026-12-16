/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cfea4 — S705 CM4 image, flash 0x081CFEA4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cfea4__081cfea4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   cbz r0, .L81cfeb2_081cfea4
 *   mov.w r2, #0x126
 *   .L81cfeac_081cfea4:
 *   strh.w r2, [r3, #0x86]
 *   bx lr
 *   .L81cfeb2_081cfea4:
 *   movs r2, #0x26
 *   b .L81cfeac_081cfea4
 *   .word 0xa2090000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cfea4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa2090000u;
    uint32_t r2;
    uint32_t r0 = a0;
    if (r0 == 0) {
        goto L81cfeb2_081cfea4;
    }
    r2 = 0x126;
L81cfeac_081cfea4:
    *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x86) = (uint16_t)r2;
    return r0;
L81cfeb2_081cfea4:
    r2 = 0x26;
    goto L81cfeac_081cfea4;
}
