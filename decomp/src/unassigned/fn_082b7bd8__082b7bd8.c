/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082b7bd8 — S705 CM4 image, flash 0x082B7BD8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082b7bd8__082b7bd8.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r0, #1
 *   strb.w r0, [r1, #0x74]
 *   b.w ext_082b7b18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b7b18(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b7bd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 0x74) = (uint8_t)r0;
    return ext_082b7b18(r0, r1, a2, a3);
}
