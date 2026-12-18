/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082ac344 — S705 CM4 image, flash 0x082AC344, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082ac344__082ac344.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r5, r1
 *   mov r4, r0
 *   adds r5, #2
 *   mov r6, r2
 *   ldr r0, [r2]
 *   add.w r4, r4, r5, lsl #3
 *   bl ext_08301ba8
 *   movs r3, #0
 *   str r3, [r6]
 *   str r3, [r4, #8]
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ac344(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a1;
    uint32_t r4 = a0;
    r5 = r5 + 2;
    uint32_t r6 = a2;
    uint32_t r0 = *(uint32_t *)(uintptr_t)a2;
    r4 = r4 + (r5 << 3);
    r0 = ext_08301ba8(r0, a1, a2, a3);
    uint32_t r3 = 0;
    *(uint32_t *)(uintptr_t)r6 = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 8) = r3;
    return r0;
}
