/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0826ab84 — S705 CM4 image, flash 0x0826AB84, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826ab84__0826ab84.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strb.w r3, [r0, #0x38]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0826ab84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x38) = 0;
    return a0;
}
