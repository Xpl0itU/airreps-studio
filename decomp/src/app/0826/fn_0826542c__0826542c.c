/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0826542c — S605 CM4 image, flash 0x0826542C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0826542c__0826542c.c.
 *
 * Original disassembly:
 *   cbz r0, .L8265434_0826542c
 *   movs r3, #2
 *   str r3, [r0]
 *   movs r0, #1
 *   .L8265434_0826542c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0826542c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        *(uint32_t *)(uintptr_t)a0 = 2;
        return 1;
    }
    return a0;
}
