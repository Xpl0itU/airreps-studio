/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08235d1c — S705 CM4 image, flash 0x08235D1C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08235d1c__08235d1c.c.
 *
 * Original disassembly:
 *   ldr.w r3, [r0, #0xc4]
 *   cmp r3, #0xc
 *   itte ls
 *   ldrls r2, [pc, #8]
 *   ldrls.w r0, [r2, r3, lsl #2]
 *   movwhi.w r0, #0xbb80
 *   bx lr
 *   .word 0x1420744c  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235d1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc4);
    if (r3 <= 0xc) {
        uint32_t r2 = 0x1420744c;
        return *(uint32_t *)((uint8_t *)(uintptr_t)r2 + (r3 << 2));
    } else {
        return 0xbb80;
    }
}
