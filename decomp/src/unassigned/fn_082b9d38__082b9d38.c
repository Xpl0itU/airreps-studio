/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082b9d38 — S605 CM4 image, flash 0x082B9D38, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b9d38__082b9d38.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r0, #1
 *   strb.w r0, [r1, #0x74]
 *   b.w ext_082b9c78
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b9c78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b9d38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 0x74) = (uint8_t)r0;
    return ext_082b9c78(r0, r1, a2, a3);
}
