/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081fa384 — S605 CM4 image, flash 0x081FA384, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fa384__081fa384.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081fec00
 *   cmp r0, #2
 *   ite ne
 *   movne r0, #0
 *   moveq r0, #5
 *   cmp r4, #1
 *   it ne
 *   orrne.w r0, r0, #0x80
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fec00(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fa384(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = r0;

    r0 = ext_081fec00(r0, r1, r2, r3);
    if (r0 != 2) {
        r0 = 0;
    } else {
        r0 = 5;
    }
    if (r4 != 1) {
        r0 = r0 | 0x80u;
    }
    return r0;
}
