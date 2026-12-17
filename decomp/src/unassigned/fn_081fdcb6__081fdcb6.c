/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081fdcb6 — S605 CM4 image, flash 0x081FDCB6, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fdcb6__081fdcb6.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   add r1, sp, #4
 *   movs r0, #1
 *   str r4, [sp, #4]
 *   bl ext_08305768
 *   cmp r0, r4
 *   ite ge
 *   ldrge r0, [sp, #4]
 *   movlt r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305768(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fdcb6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t slot = 0;
    uint32_t r4 = 0;
    uint32_t r0 = ext_08305768(1u, (uint32_t)(uintptr_t)&slot, a2, a3);
    if ((int32_t)r0 >= (int32_t)r4) {
        r0 = slot;
    } else {
        r0 = r4;
    }
    return r0;
}
