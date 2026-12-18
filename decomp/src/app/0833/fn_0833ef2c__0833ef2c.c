/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833ef2c — S705 CM4 image, flash 0x0833EF2C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833ef2c__0833ef2c.c.
 *
 * Original disassembly:
 *   cbz r0, .L833ef32_0833ef2c
 *   ldr.w r0, [r0, #-0xc]
 *   .L833ef32_0833ef2c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833ef2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 != 0) {
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 - 0xc);
    }
    return r0;
}
