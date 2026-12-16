/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081f9868 — S705 CM4 image, flash 0x081F9868, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f9868__081f9868.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081fe0e0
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

uint32_t ext_081fe0e0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f9868(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081fe0e0(a0, a1, a2, a3);
    if (r0 == 2) {
        r0 = 5;
    } else {
        r0 = 0;
    }
    if (r4 != 1) {
        r0 |= 0x80;
    }
    return r0;
}
