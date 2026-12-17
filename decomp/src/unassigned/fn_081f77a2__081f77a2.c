/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081f77a2 — S605 CM4 image, flash 0x081F77A2, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f77a2__081f77a2.c.
 *
 * Original disassembly:
 *   cbz r0, .L81f77a8_081f77a2
 *   movs r3, #0
 *   strb r3, [r0, #4]
 *   .L81f77a8_081f77a2:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f77a2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        uint32_t r3 = 0;
        *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint8_t)r3;
    }
    return a0;
}
