/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0827ddac — S705 CM4 image, flash 0x0827DDAC, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827ddac__0827ddac.c.
 *
 * Original disassembly:
 *   lsrs r3, r1, #8
 *   strb r3, [r0, #1]
 *   strb r1, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827ddac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 >> 8;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = (uint8_t)r3;
    *(uint8_t *)(uintptr_t)a0 = (uint8_t)a1;
    return a0;
}
