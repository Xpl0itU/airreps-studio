/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081ece7a — S605 CM4 image, flash 0x081ECE7A, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ece7a__081ece7a.c.
 *
 * Original disassembly:
 *   cmp r0, #0xff
 *   push {r3, lr}
 *   beq .L81ece88_081ece7a
 *   bl ext_081ec584
 *   movs r0, #0
 *   .L81ece86_081ece7a:
 *   pop {r3, pc}
 *   .L81ece88_081ece7a:
 *   mov.w r0, #-1
 *   b .L81ece86_081ece7a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ec584(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ece7a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0xff) {
        return 0xffffffffu;
    }
    (void)ext_081ec584(a0, a1, a2, a3);
    return 0;
}
