/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081fe868 — S705 CM4 image, flash 0x081FE868, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fe868__081fe868.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   movs r0, #0
 *   bl ext_081fdfd0
 *   cbz r0, .L81fe878_081fe868
 *   ldrb r0, [r0, #0xe]
 *   .L81fe876_081fe868:
 *   pop {r3, pc}
 *   .L81fe878_081fe868:
 *   movs r0, #1
 *   b .L81fe876_081fe868
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdfd0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fe868(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = r0;
    r0 = 0;
    r0 = ext_081fdfd0(r0, r1, r2, r3);
    if (r0 != 0) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xe);
    } else {
        r0 = 1;
    }
L81fe876_081fe868:
    return r0;
}
