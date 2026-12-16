/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08271154 — S705 CM4 image, flash 0x08271154, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08271154__08271154.c.
 *
 * Original disassembly:
 *   ldrh r2, [r0, #0x14]
 *   ldrh r3, [r1]
 *   tst r2, r3
 *   ite ne
 *   movne r0, #1
 *   moveq r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08271154(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x14);
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1);
    return ((r2 & r3) != 0) ? 1u : 0u;
}
