/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824223c — S705 CM4 image, flash 0x0824223C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824223c__0824223c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   add.w r0, r3, r0, lsl #4
 *   strh r1, [r0, #6]
 *   bx lr
 *   .word 0x1423a87e  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0824223c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x1423a87e + (a0 << 4);
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 6) = (uint16_t)a1;
    return r0;
}
