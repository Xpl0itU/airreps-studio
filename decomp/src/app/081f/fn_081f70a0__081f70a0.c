/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081f70a0 — S705 CM4 image, flash 0x081F70A0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f70a0__081f70a0.c.
 *
 * Original disassembly:
 *   cbz r0, .L81f70a6_081f70a0
 *   movs r3, #0
 *   strb r3, [r0, #0x10]
 *   .L81f70a6_081f70a0:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f70a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = 0;
    }
    return a0;
}
