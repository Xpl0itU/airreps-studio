/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08274eec — S605 CM4 image, flash 0x08274EEC, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08274eec__08274eec.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08273bb4
 *   cbz r0, .L8274ef6_08274eec
 *   ldrh r0, [r0, #4]
 *   .L8274ef6_08274eec:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08273bb4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08274eec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08273bb4(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
    }
    return r0;
}
