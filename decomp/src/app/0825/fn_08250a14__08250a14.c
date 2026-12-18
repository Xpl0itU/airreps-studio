/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08250a14 — S605 CM4 image, flash 0x08250A14, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08250a14__08250a14.c.
 *
 * Original disassembly:
 *   cbz r1, .L8250a18_08250a14
 *   strb r0, [r1]
 *   .L8250a18_08250a14:
 *   cbz r2, .L8250a1e_08250a14
 *   lsrs r0, r0, #0x10
 *   strb r0, [r2]
 *   .L8250a1e_08250a14:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08250a14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (a1 != 0) {
        *(uint8_t *)(uintptr_t)a1 = (uint8_t)r0;
    }
    if (a2 != 0) {
        r0 = r0 >> 16;
        *(uint8_t *)(uintptr_t)a2 = (uint8_t)r0;
    }
    return r0;
}
