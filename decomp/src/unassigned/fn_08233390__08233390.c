/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08233390 — S705 CM4 image, flash 0x08233390, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08233390__08233390.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   add r2, sp, #4
 *   str r4, [sp, #4]
 *   bl ext_081e2b8c
 *   cbnz r0, .L82333aa_08233390
 *   ldr r0, [sp, #4]
 *   subs r0, r0, r4
 *   it ne
 *   movne r0, #1
 *   .L82333a6_08233390:
 *   add sp, #8
 *   pop {r4, pc}
 *   .L82333aa_08233390:
 *   mov r0, r4
 *   b .L82333a6_08233390
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2b8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08233390(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stack0 = 0;
    uint32_t r4 = 0;
    uint32_t r2 = (uint32_t)(uintptr_t)&stack0;
    stack0 = r4;
    uint32_t r0 = ext_081e2b8c(a0, a1, r2, a3);
    if (r0 != 0)
        goto L82333aa_08233390;
    r0 = stack0;
    r0 = r0 - r4;
    if (r0 != 0)
        r0 = 1;
L82333a6_08233390:
    return r0;
L82333aa_08233390:
    r0 = r4;
    goto L82333a6_08233390;
}
