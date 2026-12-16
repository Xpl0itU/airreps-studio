/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081eda0c — S705 CM4 image, flash 0x081EDA0C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081eda0c__081eda0c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbnz r3, .L81eda1c_081eda0c
 *   bl ext_081e1dee
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   .L81eda1a_081eda0c:
 *   pop {r3, pc}
 *   .L81eda1c_081eda0c:
 *   movs r0, #2
 *   b .L81eda1a_081eda0c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e1dee(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081eda0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a3 != 0) {
        return 2;
    }
    uint32_t r0 = ext_081e1dee(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
