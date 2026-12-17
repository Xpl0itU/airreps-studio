/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081e3a58 — S605 CM4 image, flash 0x081E3A58, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e3a58__081e3a58.c.
 *
 * Original disassembly:
 *   movs r1, #0
 *   movs r2, #6
 *   str r1, [r0]
 *   strh r1, [r0, #4]
 *   add r0, r2
 *   b.w ext_0820ccfc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820ccfc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e3a58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0;
    uint32_t r2 = 6;
    *(uint32_t *)(uint8_t *)(uintptr_t)a0 = r1;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint16_t)r1;
    uint32_t r0 = a0 + r2;
    return ext_0820ccfc(r0, r1, r2, a3);
}
