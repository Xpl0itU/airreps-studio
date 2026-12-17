/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08264dbc — S605 CM4 image, flash 0x08264DBC, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08264dbc__08264dbc.c.
 *
 * Original disassembly:
 *   mov.w r3, #-0x5e000000
 *   ldr r0, [r3, #8]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08264dbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = (uint32_t)(-0x5e000000);
    return *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
}
