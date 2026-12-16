/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081ece3a — S705 CM4 image, flash 0x081ECE3A, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ece3a__081ece3a.c.
 *
 * Original disassembly:
 *   cmp r0, #0xff
 *   push {r3, lr}
 *   beq .L81ece48_081ece3a
 *   bl ext_081ec544
 *   movs r0, #0
 *   .L81ece46_081ece3a:
 *   pop {r3, pc}
 *   .L81ece48_081ece3a:
 *   mov.w r0, #-1
 *   b .L81ece46_081ece3a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ec544(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ece3a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 == 0xff) {
        goto L81ece48_081ece3a;
    }
    r0 = ext_081ec544(r0, a1, a2, a3);
    r0 = 0;
L81ece46_081ece3a:
    return r0;
L81ece48_081ece3a:
    r0 = 0xffffffffu;
    goto L81ece46_081ece3a;
}
