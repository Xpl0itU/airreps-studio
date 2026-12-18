/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e0b5c — S705 CM4 image, flash 0x081E0B5C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e0b5c__081e0b5c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr.w r0, [r3, r0, lsl #2]
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   bx lr
 *   .word 0x1420adf4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e0b5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)(0x1420adf4u + (a0 << 2));
    r0 = (r0 != 0) ? 1u : 0u;
    return r0;
}
