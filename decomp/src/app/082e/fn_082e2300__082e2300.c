/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082e2300 — S705 CM4 image, flash 0x082E2300, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082e2300__082e2300.c.
 *
 * Original disassembly:
 *   mov.w r3, #-0x50000000
 *   ldr.w r0, [r3, #0x11c]
 *   and.w r0, r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e2300(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0000000u;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x11c);
    r0 &= 1u;
    return r0;
}
