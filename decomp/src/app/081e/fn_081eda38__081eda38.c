/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081eda38 — S605 CM4 image, flash 0x081EDA38, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081eda38__081eda38.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbnz r3, .L81eda48_081eda38
 *   bl ext_081e1e36
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   .L81eda46_081eda38:
 *   pop {r3, pc}
 *   .L81eda48_081eda38:
 *   movs r0, #2
 *   b .L81eda46_081eda38
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e1e36(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081eda38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a3 != 0) {
        return 2;
    }
    uint32_t r0 = ext_081e1e36(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
