/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833577a — S705 CM4 image, flash 0x0833577A, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833577a__0833577a.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   str r3, [r0, #0x10]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833577a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r3;
    return a0;
}
