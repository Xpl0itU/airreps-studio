/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082732b4 — S605 CM4 image, flash 0x082732B4, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082732b4__082732b4.c.
 *
 * Original disassembly:
 *   ldrh r2, [r0, #0x14]
 *   ldrh r3, [r1]
 *   tst r2, r3
 *   ite ne
 *   movne r0, #1
 *   moveq r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082732b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x14);
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1);
    uint32_t r0;
    if ((r2 & r3) != 0) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}
