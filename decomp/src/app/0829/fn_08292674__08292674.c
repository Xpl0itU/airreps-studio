/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08292674 — S705 CM4 image, flash 0x08292674, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08292674__08292674.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r3, #0
 *   mov r4, r0
 *   add r0, sp, #4
 *   str r3, [sp, #4]
 *   bl ext_08275270
 *   cmp r0, #1
 *   ittt hi
 *   ldrhi r3, [sp, #4]
 *   addhi r3, #8
 *   strhi r3, [r4, #4]
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08275270(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08292674(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t slot = 0;
    uint32_t r4 = a0;
    uint32_t r0 = ext_08275270((uint32_t)(uintptr_t)&slot, a1, a2, 0);
    if (r0 > 1) {
        uint32_t r3 = slot;
        r3 += 8;
        *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r3;
    }
    return r0;
}
