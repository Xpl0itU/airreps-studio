/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08271162 — S705 CM4 image, flash 0x08271162, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08271162__08271162.c.
 *
 * Original disassembly:
 *   ldrb.w r0, [r0, #0x20]
 *   ldrb r3, [r1]
 *   subs r3, r0, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08271162(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x20);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1);
    r3 = r0 - r3;
    return (r3 == 0) ? 1u : 0u;
}
