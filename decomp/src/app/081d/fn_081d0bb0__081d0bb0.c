/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081d0bb0 — S705 CM4 image, flash 0x081D0BB0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d0bb0__081d0bb0.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   push {r3, lr}
 *   bne .L81d0bbe_081d0bb0
 *   bl ext_081d089c
 *   .L81d0bba_081d0bb0:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .L81d0bbe_081d0bb0:
 *   bl ext_081d0a58
 *   b .L81d0bba_081d0bb0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d089c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0a58(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d0bb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 2) {
        (void)ext_081d089c(a0, a1, a2, a3);
    } else {
        (void)ext_081d0a58(a0, a1, a2, a3);
    }
    return 0;
}
