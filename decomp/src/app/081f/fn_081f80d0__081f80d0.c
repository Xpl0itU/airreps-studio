/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081f80d0 — S605 CM4 image, flash 0x081F80D0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f80d0__081f80d0.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   bne .L81f80d8_081f80d0
 *   b.w ext_081f67c0
 *   .L81f80d8_081f80d0:
 *   movs r0, #0xf
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f67c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f80d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 1) {
        return ext_081f67c0(a0, a1, a2, a3);
    }
    return 0xf;
}
