/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082430b0 — S605 CM4 image, flash 0x082430B0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082430b0__082430b0.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   bne .L82430ba_082430b0
 *   movs r0, #0
 *   b.w ext_0824308c
 *   .L82430ba_082430b0:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824308c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082430b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 1) {
        return a0;
    }
    return ext_0824308c(0, a1, a2, a3);
}
