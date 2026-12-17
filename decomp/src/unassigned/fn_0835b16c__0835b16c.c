/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0835b16c — S605 CM4 image, flash 0x0835B16C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835b16c__0835b16c.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   strb r2, [r0, #3]
 *   b.w ext_0835b064
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835b064(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835b16c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 3) = (uint8_t)r2;
    return ext_0835b064(a0, a1, r2, a3);
}
