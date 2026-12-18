/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08228f00 — S705 CM4 image, flash 0x08228F00, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08228f00__08228f00.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   str r0, [r3, #4]
 *   strb r2, [r3, #8]
 *   strb r2, [r3]
 *   movs r0, #0
 *   bx lr
 *   .word 0x14235664  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08228f00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t base = 0x14235664u;
    *(uint32_t *)((uint8_t *)(uintptr_t)base + 4) = a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)base + 8) = 1;
    *(uint8_t *)(uintptr_t)base = 1;
    return 0;
}
