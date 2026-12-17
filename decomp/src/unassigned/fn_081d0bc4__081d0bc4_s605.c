/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081d0bc4 — S605 CM4 image, flash 0x081D0BC4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d0bc4__081d0bc4.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   push {r3, lr}
 *   bne .L81d0bd2_081d0bc4
 *   bl ext_083060d8
 *   .L81d0bce_081d0bc4:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .L81d0bd2_081d0bc4:
 *   bl ext_081d0a84
 *   b .L81d0bce_081d0bc4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0a84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083060d8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d0bc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 2) {
        (void)ext_083060d8(a0, a1, a2, a3);
    } else {
        (void)ext_081d0a84(a0, a1, a2, a3);
    }
    return 0;
}
