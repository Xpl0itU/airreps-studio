/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d76b4 — S605 CM4 image, flash 0x082D76B4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d76b4__082d76b4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #0xff
 *   str r2, [r3, #0x1c]
 *   movs r2, #0
 *   str r2, [r3, #0x14]
 *   bx lr
 *   .word 0x0402445c  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d76b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x0402445cu;
    uint32_t r2 = 0xff;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1c) = r2;
    r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x14) = r2;
    return a0;
}
