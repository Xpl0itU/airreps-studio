/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08356dac — S605 CM4 image, flash 0x08356DAC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08356dac__08356dac.c.
 *
 * Original disassembly:
 *   cmp r0, r1
 *   it ge
 *   movge r0, r1
 *   bic.w r0, r0, r0, asr #31
 *   uxtb r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08356dac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if ((int32_t)a0 >= (int32_t)a1) {
        r0 = a1;
    }
    if ((r0 & 0x80000000u) != 0) {
        r0 = 0;
    }
    return r0 & 0xffu;
}
