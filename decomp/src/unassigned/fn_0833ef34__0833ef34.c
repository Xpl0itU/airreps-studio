/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833ef34 — S705 CM4 image, flash 0x0833EF34, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833ef34__0833ef34.c.
 *
 * Original disassembly:
 *   cbz r0, .L833ef3c_0833ef34
 *   ldrh.w r0, [r0, #-0x4]
 *   bx lr
 *   .L833ef3c_0833ef34:
 *   movw.w r0, #0xffff
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833ef34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return *(uint16_t *)((uint8_t *)(uintptr_t)a0 - 0x4);
    }
    return 0xffff;
}
