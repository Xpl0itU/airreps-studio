/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0835e190 — S605 CM4 image, flash 0x0835E190, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835e190__0835e190.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r0
 *   mov r4, r1
 *   add.w r0, r2, #0xc
 *   movs r1, #2
 *   bl ext_08342bf8
 *   cbz r0, .L835e1aa_0835e190
 *   movs r3, #0xc
 *   strh r3, [r0]
 *   strb r5, [r0, #9]
 *   strb r4, [r0, #0xa]
 *   .L835e1aa_0835e190:
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342bf8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835e190(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4, r5;
    r5 = r0;
    r4 = r1;
    r0 = r2 + 0xc;
    r1 = 2;
    r0 = ext_08342bf8(r0, r1, r2, r3);
    if (r0 == 0)
        return r0;
    r3 = 0xc;
    *(uint16_t *)((uint8_t *)(uintptr_t)r0) = (uint16_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 9) = (uint8_t)r5;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xa) = (uint8_t)r4;
    return r0;
}
