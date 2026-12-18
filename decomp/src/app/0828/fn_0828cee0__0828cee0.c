/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0828cee0 — S605 CM4 image, flash 0x0828CEE0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828cee0__0828cee0.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   strb.w r2, [r0, #0x2a]
 *   b.w ext_08278354
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08278354(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828cee0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x2a) = 0;
    return ext_08278354(a0, a1, 0, a3);
}
