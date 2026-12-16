/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0827dcf2 — S705 CM4 image, flash 0x0827DCF2, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827dcf2__0827dcf2.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #1]
 *   cmp r3, #0xe
 *   ite eq
 *   ldrbeq r0, [r0, #6]
 *   ldrbne r0, [r0, #3]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827dcf2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    if (r3 == 0xe) {
        return *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
}
