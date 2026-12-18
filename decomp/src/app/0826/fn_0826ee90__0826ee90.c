/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0826ee90 — S605 CM4 image, flash 0x0826EE90, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0826ee90__0826ee90.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08273694
 *   cbz r0, .L826ee9a_0826ee90
 *   ldrh r0, [r0, #0x16]
 *   .L826ee9a_0826ee90:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08273694(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826ee90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08273694(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x16);
    }
    return r0;
}
