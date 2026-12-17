/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0834028c — S605 CM4 image, flash 0x0834028C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834028c__0834028c.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   push {r3, lr}
 *   bne .L834029a_0834028c
 *   bl ext_08340240
 *   .L8340296_0834028c:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .L834029a_0834028c:
 *   bl ext_0836237c
 *   b .L8340296_0834028c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08340240(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836237c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834028c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 2u) {
        (void)ext_08340240(a0, a1, a2, a3);
    } else {
        (void)ext_0836237c(a0, a1, a2, a3);
    }
    return 0;
}
