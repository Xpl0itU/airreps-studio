/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fd30c — S705 CM4 image, flash 0x081FD30C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd30c__081fd30c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r2, [r3, #0x1c]
 *   bfi.w r2, r0, #8, #5
 *   str r2, [r3, #0x1c]
 *   bx lr
 *   .word 0xa00d0000  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fd30c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa00d0000u;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1c);
    r2 = (r2 & ~(0x1fu << 8)) | ((a0 & 0x1fu) << 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1c) = r2;
    return a0;
}
