/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08286864 — S605 CM4 image, flash 0x08286864, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08286864__08286864.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r1
 *   ldrh r1, [r0, #4]
 *   ldrh r0, [r3, #4]
 *   bl ext_08285f98
 *   cbz r0, .L828687a_08286864
 *   ldrb r0, [r0, #0x1d]
 *   subs r3, r0, #6
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L828687a_08286864:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08285f98(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08286864(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = r1;
    r1 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r0 = ext_08285f98(r0, r1, r2, r3);
    if (r0 == 0)
        goto L828687a_08286864;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x1d);
    r3 = r0 - 6;
    {
        uint32_t carry = (r3 == 0) ? 1u : 0u;
        r0 = 0u - r3;
        r0 = r0 + r3 + carry;
    }
L828687a_08286864:
    return r0;
}
