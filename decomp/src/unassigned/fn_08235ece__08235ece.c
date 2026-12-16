/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08235ece — S705 CM4 image, flash 0x08235ECE, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08235ece__08235ece.c.
 *
 * Original disassembly:
 *   cbz r0, .L8235eda_08235ece
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   b.w ext_08301448
 *   .L8235eda_08235ece:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301448(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08235ece(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    return ext_08301448(a0, 0, 0, 0);
}
