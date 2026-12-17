/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082947d4 — S605 CM4 image, flash 0x082947D4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082947d4__082947d4.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r3, #0
 *   mov r4, r0
 *   add r0, sp, #4
 *   str r3, [sp, #4]
 *   bl ext_082773d0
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

uint32_t ext_082773d0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082947d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t slot = 0;
    uint32_t r0;
    uint32_t r3 = 0;
    uint32_t r4 = a0;
    r0 = (uint32_t)(uintptr_t)&slot;
    r3 = 0;
    slot = r3;
    r0 = ext_082773d0(r0, a1, a2, r3);
    if (r0 > 1) {
        r3 = slot;
        r3 = r3 + 8;
        *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r3;
    }
    return r0;
}
