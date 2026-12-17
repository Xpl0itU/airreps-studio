/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08239a96 — S605 CM4 image, flash 0x08239A96, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08239a96__08239a96.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L8239aa2_08239a96
 *   str r3, [r1]
 *   movs r0, #0
 *   str r3, [r2]
 *   bx lr
 *   .L8239aa2_08239a96:
 *   mvn.w r0, #2
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08239a96(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a0;
    if (r3 == 0)
        return ~2u;
    *(uint32_t *)(uintptr_t)a1 = r3;
    *(uint32_t *)(uintptr_t)a2 = r3;
    return 0;
}
