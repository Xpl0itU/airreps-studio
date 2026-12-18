/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08222ca8 — S605 CM4 image, flash 0x08222CA8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08222ca8__08222ca8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082237e4
 *   cbz r0, .L8222cb2_08222ca8
 *   ldr r0, [r0, #0xc]
 *   .L8222cb2_08222ca8:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082237e4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08222ca8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082237e4(a0, a1, a2, a3);
    if (r0 == 0) {
        goto L8222cb2_08222ca8;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0xc);
L8222cb2_08222ca8:
    return r0;
}
