/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081dd9d4 — S605 CM4 image, flash 0x081DD9D4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dd9d4__081dd9d4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L81dd9e0_081dd9d4
 *   bl ext_081de43c
 *   movs r0, #0
 *   .L81dd9de_081dd9d4:
 *   pop {r3, pc}
 *   .L81dd9e0_081dd9d4:
 *   mov.w r0, #-1
 *   b .L81dd9de_081dd9d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de43c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dd9d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0xffffffffU;
    }
    (void)ext_081de43c(a0, a1, a2, a3);
    return 0;
}
