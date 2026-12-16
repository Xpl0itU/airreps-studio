/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0827e1c8 — S705 CM4 image, flash 0x0827E1C8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827e1c8__0827e1c8.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L827e1d8_0827e1c8
 *   ldrb r0, [r3, #4]
 *   ldrb r3, [r1]
 *   subs r3, r0, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L827e1d8_0827e1c8:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827e1c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a0;
    uint32_t r0;
    (void)a2;
    (void)a3;
    if (r3 == 0) {
        return 1;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = *(uint8_t *)(uintptr_t)a1;
    r3 = r0 - r3;
    r0 = (uint32_t)(0u - r3);
    r0 = r0 + r3 + (r3 == 0 ? 1u : 0u);
    return r0;
}
