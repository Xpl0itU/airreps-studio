/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082632cc — S705 CM4 image, flash 0x082632CC, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082632cc__082632cc.c.
 *
 * Original disassembly:
 *   cbz r0, .L82632d4_082632cc
 *   movs r3, #2
 *   str r3, [r0]
 *   movs r0, #1
 *   .L82632d4_082632cc:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082632cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 != 0) {
        uint32_t r3 = 2;
        *(uint32_t *)(uintptr_t)r0 = r3;
        r0 = 1;
    }
    return r0;
}
