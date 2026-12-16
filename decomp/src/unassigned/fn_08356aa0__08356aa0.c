/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08356aa0 — S705 CM4 image, flash 0x08356AA0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08356aa0__08356aa0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   str.w r0, [r3, #0x324]
 *   str.w r1, [r3, #0x328]
 *   bx lr
 *   .word 0xb0010000  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08356aa0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = 0xb0010000;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0x324) = a0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0x328) = a1;
    return a0;
}
