/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081cc0c6 — S605 CM4 image, flash 0x081CC0C6, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081cc0c6__081cc0c6.c.
 *
 * Original disassembly:
 *   movs r3, #1
 *   strb.w r3, [r0, #0x51]
 *   strb.w r3, [r0, #0x50]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc0c6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x51) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x50) = (uint8_t)r3;
    return a0;
}
