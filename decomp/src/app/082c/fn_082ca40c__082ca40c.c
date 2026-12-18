/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082ca40c — S705 CM4 image, flash 0x082CA40C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082ca40c__082ca40c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #0
 *   strd.w r2, r2, [r3, #0x64]
 *   bx lr
 *   .word 0x142428e8  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ca40c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)0x142428e8u + 0x64) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)0x142428e8u + 0x68) = r2;
    return a0;
}
