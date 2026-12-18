/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082b7be4 — S705 CM4 image, flash 0x082B7BE4, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082b7be4__082b7be4.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   mov r1, r0
 *   strb.w r3, [r0, #0x74]
 *   movs r0, #1
 *   b.w ext_082b7b78
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b7b78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b7be4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r1 = a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x74) = (uint8_t)r3;
    uint32_t r0 = 1;
    return ext_082b7b78(r0, r1, a2, r3);
}
