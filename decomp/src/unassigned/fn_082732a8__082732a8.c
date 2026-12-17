/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082732a8 — S605 CM4 image, flash 0x082732A8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082732a8__082732a8.c.
 *
 * Original disassembly:
 *   ldrh r0, [r0, #0x16]
 *   ldrh r3, [r1]
 *   subs r3, r0, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082732a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x16);
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1);
    r3 = r0 - r3;
    r0 = 0u - r3;
    uint32_t c = (r3 == 0) ? 1u : 0u;
    r0 = r0 + r3 + c;
    return r0;
}
