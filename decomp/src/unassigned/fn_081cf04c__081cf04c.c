/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081cf04c — S705 CM4 image, flash 0x081CF04C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cf04c__081cf04c.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   add r0, sp, #4
 *   str r4, [sp, #4]
 *   bl ext_081cf58c
 *   cbnz r0, .L81cf060_081cf04c
 *   ldr r0, [sp, #4]
 *   .L81cf05c_081cf04c:
 *   add sp, #8
 *   pop {r4, pc}
 *   .L81cf060_081cf04c:
 *   mov r0, r4
 *   b .L81cf05c_081cf04c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf58c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cf04c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t slot = 0;
    uint32_t r0 = (uint32_t)(uintptr_t)&slot;
    slot = r4;
    r0 = ext_081cf58c(r0, a1, a2, a3);
    if (r0 != 0) {
        goto L81cf060_081cf04c;
    }
    r0 = slot;
L81cf05c_081cf04c:
    return r0;
L81cf060_081cf04c:
    r0 = r4;
    goto L81cf05c_081cf04c;
}
