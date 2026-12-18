/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082881f8 — S705 CM4 image, flash 0x082881F8, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082881f8__082881f8.c.
 *
 * Original disassembly:
 *   str r1, [r0, #0x30]
 *   adds r0, #0x2c
 *   b.w ext_0827de50
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827de50(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082881f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x30) = a1;
    return ext_0827de50(a0 + 0x2c, a1, a2, a3);
}
