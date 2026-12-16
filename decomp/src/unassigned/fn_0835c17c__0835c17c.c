/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0835c17c — S705 CM4 image, flash 0x0835C17C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835c17c__0835c17c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r2
 *   ldrh r2, [r1, #6]
 *   subs r0, r0, r2
 *   lsls r2, r0, #0x10
 *   bmi .L835c196_0835c17c
 *   movs r2, #5
 *   adds r1, #1
 *   mov r0, r3
 *   bl ext_0833acd8
 *   movs r0, #1
 *   .L835c194_0835c17c:
 *   pop {r3, pc}
 *   .L835c196_0835c17c:
 *   movs r0, #0
 *   b .L835c194_0835c17c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833acd8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835c17c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a2;
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 6);
    uint32_t r0 = a0 - r2;
    r2 = r0 << 0x10;
    if ((int32_t)r2 < 0) {
        return 0;
    }
    r2 = 5;
    uint32_t r1 = a1 + 1;
    r0 = r3;
    (void)ext_0833acd8(r0, r1, r2, r3);
    return 1;
}
