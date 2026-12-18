/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08284704 — S705 CM4 image, flash 0x08284704, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08284704__08284704.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r1
 *   ldrh r1, [r0, #4]
 *   ldrh r0, [r3, #4]
 *   bl ext_08283e38
 *   cbz r0, .L828471a_08284704
 *   ldrb r0, [r0, #0x1d]
 *   subs r3, r0, #6
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L828471a_08284704:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283e38(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08284704(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1;
    uint32_t r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r0 = ext_08283e38(r0, r1, a2, r3);
    if (r0 != 0) {
        uint32_t carry;
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x1d);
        r3 = r0 - 6;
        carry = (r3 == 0) ? 1u : 0u;
        r0 = (0u - r3) + r3 + carry;
    }
    return r0;
}
