/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ebdf4 — S705 CM4 image, flash 0x081EBDF4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ebdf4__081ebdf4.c.
 *
 * Original disassembly:
 *   cmp r0, #0xf
 *   bhi .L81ebe00_081ebdf4
 *   ldr r3, [pc, #0x14]
 *   str.w r1, [r3, r0, lsl #2]
 *   bx lr
 *   .L81ebe00_081ebdf4:
 *   ldr r1, [pc, #0x10]
 *   movw.w r2, #0x355
 *   add.w r0, r1, #0x3a
 *   b.w ext_08264098
 *   .word 0x14231164  @ pool +0x1c
 *   .word 0x0602071b  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ebdf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 0xf) {
        *(uint32_t *)((uint8_t *)(uintptr_t)0x14231164 + (a0 << 2)) = a1;
        return a0;
    }
    uint32_t r1 = 0x0602071b;
    uint32_t r2 = 0x355;
    uint32_t r0 = r1 + 0x3a;
    return ext_08264098(r0, r1, r2, a3);
}
