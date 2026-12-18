/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08342b80 — S605 CM4 image, flash 0x08342B80, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08342b80__08342b80.c.
 *
 * Original disassembly:
 *   cbz r0, .L8342b88_08342b80
 *   ldrh.w r0, [r0, #-0x4]
 *   bx lr
 *   .L8342b88_08342b80:
 *   movw.w r0, #0xffff
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08342b80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 != 0) {
        r0 = (uint32_t)*(uint16_t *)((uint8_t *)(uintptr_t)r0 - 0x4);
        return r0;
    }
    r0 = 0xffff;
    return r0;
}
