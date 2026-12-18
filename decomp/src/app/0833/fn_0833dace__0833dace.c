/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833dace — S705 CM4 image, flash 0x0833DACE, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833dace__0833dace.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   mov r5, r1
 *   movs r4, #0
 *   add r1, sp, #4
 *   str r4, [sp, #4]
 *   bl ext_0835e700
 *   cbnz r0, .L833dae8_0833dace
 *   ldr r3, [sp, #4]
 *   str r3, [r5]
 *   movs r0, #1
 *   .L833dae4_0833dace:
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .L833dae8_0833dace:
 *   mov r0, r4
 *   b .L833dae4_0833dace
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e700(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833dace(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t slot = 0;
    uint32_t r0 = ext_0835e700(a0, (uint32_t)(uintptr_t)&slot, a2, a3);
    if (r0 != 0)
        return r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1) = slot;
    return 1;
}
