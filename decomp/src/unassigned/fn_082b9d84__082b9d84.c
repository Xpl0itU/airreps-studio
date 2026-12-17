/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082b9d84 — S605 CM4 image, flash 0x082B9D84, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b9d84__082b9d84.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   mov r1, r0
 *   strb.w r3, [r0, #0x256]
 *   movs r0, #2
 *   b.w ext_082b9cd8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b9cd8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b9d84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r1 = a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x256) = (uint8_t)r3;
    uint32_t r0 = 2;
    return ext_082b9cd8(r0, r1, a2, r3);
}
